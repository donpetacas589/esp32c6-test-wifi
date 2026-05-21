#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <MPU6050_light.h> // Librería más flexible para clones
#include "config.h"
#include "gesture.h"
#include "iir_filter.h"
#include "wifi_speedtest.h"

// ─── Hardware ─────────────────────────────────────────────
MPU6050 mpu(Wire);

// ─── Filtro Butterworth: fs=200Hz (delay 5ms), fc=8Hz, 3ch ─
static ButterworthLPF lpf(200.0f, 8.0f, 3);

// ─── MQTT ─────────────────────────────────────────────────
WiFiClient   _wifiClient;
PubSubClient mqtt(_wifiClient);

// ─── Timing ───────────────────────────────────────────────
static const unsigned long INTERVAL_MS = 1000 / PUBLISH_HZ;
static unsigned long _lastPublish = 0;

// ─── Integración giroscopio filtrado → ángulo ────────────
static float _pitch = 0.0f;
static float _roll  = 0.0f;
static unsigned long _lastGyro = 0;

// ─── MQTT reconnect ───────────────────────────────────────
static void _reconnect() {
    while (!mqtt.connected()) {
        Serial.print("[MQTT] Conectando...");
        if (mqtt.connect(MQTT_CLIENT_ID)) {
            Serial.println(" OK");
        } else {
            Serial.printf(" fallo rc=%d, reintento en 3s\n", mqtt.state());
            delay(3000);
        }
    }
}

// ═════════════════════════════════════════════════════════
void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("\n=== Guante Mini Sumo (ESP32-C6) - MPU6050_light ===");

    Wire.begin(PIN_SDA, PIN_SCL);
    
    // Inicializar MPU6050 con la librería light
    byte status = mpu.begin();
    Serial.print(F("[MPU6050] Estado: "));
    Serial.println(status);
    
    if (status != 0) {
        Serial.println(F("[ERROR] No se pudo iniciar el MPU6050"));
        while (1) delay(10);
    }

    Serial.println(F("[OK] MPU6050 detectado. Calibrando... NO MOVER EL GUANTE"));
    delay(1000);
    mpu.calcOffsets(true, true); // Calibrar acelerómetro y giroscopio
    Serial.println(F("[OK] Calibración finalizada."));

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Serial.print("[WiFi] Conectando");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500); Serial.print(".");
    }
    Serial.printf("\n[WiFi] IP: %s\n", WiFi.localIP().toString().c_str());

    mqtt.setServer(MQTT_BROKER, MQTT_PORT);
    mqtt.setBufferSize(256);
    _reconnect();

    wifi_speedtest_init();

    _lastGyro = micros();
    Serial.println("[OK] Sistema listo.");
}

void loop() {
    if (!mqtt.connected()) _reconnect();
    mqtt.loop();

    wifi_speedtest_loop();

    // Actualizar datos del sensor
    mpu.update();

    // ── Leer giroscopio (en grados por segundo) ──────────
    float raw[3] = {
        mpu.getGyroX(),
        mpu.getGyroY(),
        mpu.getGyroZ()
    };
    
    // ── Aplicar filtro IIR ───────────────────────────────
    float fil[3];
    lpf.update(raw, fil);

    // ── Integrar giroscopio filtrado → ángulo ──────────
    unsigned long now_us = micros();
    float dt = (now_us - _lastGyro) / 1e6f;
    _lastGyro = now_us;

    _pitch += fil[0] * dt;
    _roll  += fil[1] * dt;

    // Limitar ángulos
    _pitch = constrain(_pitch, -90.0f, 90.0f);
    _roll  = constrain(_roll,  -90.0f, 90.0f);

    // Pequeño retorno a cero si no hay movimiento (drift compensation simple)
    if (fabsf(fil[0]) < 1.5f) _pitch *= 0.95f;
    if (fabsf(fil[1]) < 1.5f) _roll  *= 0.95f;

    // ── Publicar a la frecuencia definida ────────────────
    unsigned long now_ms = millis();
    if (now_ms - _lastPublish >= INTERVAL_MS) {

        GestureResult g_res = gesture_map(_pitch, _roll);

        char cmdMsg[8];
        if (g_res.cmd == 'S') {
            snprintf(cmdMsg, sizeof(cmdMsg), "S");
        } else {
            snprintf(cmdMsg, sizeof(cmdMsg), "V%d", g_res.velocity);
            mqtt.publish(TOPIC_CMD, cmdMsg);
            snprintf(cmdMsg, sizeof(cmdMsg), "%c", g_res.cmd);
        }
        mqtt.publish(TOPIC_CMD, cmdMsg);

        char tele[220];
        snprintf(tele, sizeof(tele),
            "{\"pitch\":%.2f,\"roll\":%.2f,"
            "\"gx_f\":%.2f,\"gy_f\":%.2f,\"gz_f\":%.2f,"
            "\"cmd\":\"%c\",\"vel\":%d}",
            _pitch, _roll,
            fil[0], fil[1], fil[2],
            g_res.cmd, g_res.velocity
        );
        mqtt.publish(TOPIC_TELE_G, tele);

        wifi_speedtest_increment_mqtt_count();

        Serial.printf("P:%6.1f R:%6.1f -> %c vel:%3d\n",
                      _pitch, _roll, g_res.cmd, g_res.velocity);

        _lastPublish = now_ms;
    }

    delay(5);
}
