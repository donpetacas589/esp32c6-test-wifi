#include "wifi_speedtest.h"
#include "config.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <PubSubClient.h>
#include <vector>
#include <cmath>

// ─── Estado global ────────────────────────────────────────
static WiFiMetrics _metrics = {0};
static unsigned long _last_test = 0;
static bool _is_testing = false;
static uint32_t _mqtt_message_count = 0;
static unsigned long _mqtt_count_reset = 0;

// ─── Medir RSSI (potencia de señal WiFi) ──────────────────
static float measure_rssi() {
    return (float)WiFi.RSSI();
}

// ─── Medir latencia con HTTP GET ──────────────────────────
static float measure_latency() {
    HTTPClient http;
    http.setConnectTimeout(2000);
    http.setTimeout(5000);

    unsigned long start = millis();
    if (!http.begin("http://10.184.83.19:3000/ping")) {
        return -1.0f;
    }

    int httpCode = http.GET();
    unsigned long elapsed = millis() - start;
    http.end();

    if (httpCode == HTTP_CODE_OK) {
        return (float)elapsed;
    }
    return -1.0f; // Error
}

// ─── Medir throughput: descargar archivo y calcular velocidad ──
static float measure_throughput() {
    HTTPClient http;
    http.setConnectTimeout(2000);
    http.setTimeout(10000);

    unsigned long start = millis();

    if (!http.begin("http://10.184.83.19:3000/testfile?size=10240")) {
        return -1.0f;
    }

    int httpCode = http.GET();

    if (httpCode != HTTP_CODE_OK) {
        http.end();
        return -1.0f;
    }

    int len = http.getSize();
    unsigned long elapsed = millis() - start;
    http.end();

    if (elapsed == 0 || len == 0) return -1.0f;

    // Calcular Mbps: (bytes * 8 bits/byte) / (ms / 1000 s) = (bytes * 8000) / ms
    float mbps = (float)(len * 8) / (float)elapsed / 1000.0f;
    return mbps;
}

// ─── Medir jitter: múltiples pings y calcular desviación ────
static float measure_jitter() {
    std::vector<float> latencies;

    for (int i = 0; i < WIFI_TEST_PING_COUNT; i++) {
        float lat = measure_latency();
        if (lat > 0) {
            latencies.push_back(lat);
        }
        delay(100); // Esperar entre pings
    }

    if (latencies.size() < 2) return -1.0f;

    // Calcular promedio
    float avg = 0;
    for (float lat : latencies) {
        avg += lat;
    }
    avg /= latencies.size();

    // Calcular desviación estándar
    float variance = 0;
    for (float lat : latencies) {
        variance += (lat - avg) * (lat - avg);
    }
    variance /= latencies.size();

    float stddev = sqrt(variance);
    return stddev;
}

// ─── Obtener mensajes por segundo ──────────────────────────
static uint32_t get_messages_per_sec() {
    unsigned long now = millis();

    if (now - _mqtt_count_reset >= 1000) {
        uint32_t mps = _mqtt_message_count;
        _mqtt_message_count = 0;
        _mqtt_count_reset = now;
        return mps;
    }

    return 0;
}

// ─── Incrementar contador de mensajes MQTT ────────────────
void wifi_speedtest_increment_mqtt_count() {
    _mqtt_message_count++;
}

// ─── Realizar todas las pruebas ──────────────────────────────
static void perform_speedtest() {
    _is_testing = true;
    Serial.println("[WiFi Test] Iniciando pruebas...");

    // RSSI
    _metrics.rssi = measure_rssi();
    Serial.printf("[WiFi Test] RSSI: %.0f dBm\n", _metrics.rssi);
    delay(500);

    // Latencia (una sola)
    _metrics.latency_ms = measure_latency();
    Serial.printf("[WiFi Test] Latencia: %.1f ms\n", _metrics.latency_ms);
    delay(500);

    // Throughput
    _metrics.throughput_mbps = measure_throughput();
    Serial.printf("[WiFi Test] Throughput: %.2f Mbps\n", _metrics.throughput_mbps);
    delay(500);

    // Jitter
    _metrics.jitter_ms = measure_jitter();
    Serial.printf("[WiFi Test] Jitter: %.2f ms\n", _metrics.jitter_ms);
    delay(500);

    // Mensajes por segundo (ya contados)
    _metrics.messages_per_sec = get_messages_per_sec();
    Serial.printf("[WiFi Test] Mensajes/seg: %u\n", _metrics.messages_per_sec);

    _metrics.timestamp = millis();
    _is_testing = false;

    Serial.println("[WiFi Test] Pruebas completadas ✓");
}

// ─── Publicar métricas a MQTT ────────────────────────────────
extern PubSubClient mqtt;

static void publish_metrics() {
    char msg[256];
    snprintf(msg, sizeof(msg),
        "{\"rssi\":%.0f,\"latency\":%.1f,\"throughput\":%.2f,\"jitter\":%.2f,\"mps\":%u,\"ts\":%lu}",
        _metrics.rssi, _metrics.latency_ms, _metrics.throughput_mbps,
        _metrics.jitter_ms, _metrics.messages_per_sec, _metrics.timestamp
    );

    mqtt.publish("wifi/speedtest/metrics", msg);
    Serial.printf("[WiFi Test] Publicado: %s\n", msg);
}

// ─── Inicializar módulo ────────────────────────────────────
void wifi_speedtest_init() {
    Serial.println("[WiFi Test] Módulo inicializado");
    _mqtt_count_reset = millis();
}

// ─── Loop principal (llamar cada iteración) ────────────────
void wifi_speedtest_loop() {
    unsigned long now = millis();

    // Ejecutar pruebas cada WIFI_TEST_INTERVAL_S
    if (now - _last_test >= (WIFI_TEST_INTERVAL_S * 1000)) {
        perform_speedtest();
        publish_metrics();
        _last_test = now;
    }
}

// ─── Obtener últimas métricas ──────────────────────────────
WiFiMetrics wifi_speedtest_get_last_metrics() {
    return _metrics;
}

// ─── ¿Está en pruebas? ─────────────────────────────────────
bool wifi_speedtest_is_testing() {
    return _is_testing;
}
