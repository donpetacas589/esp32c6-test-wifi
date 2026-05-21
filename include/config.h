#pragma once
#include <Arduino.h>

// ─────────────────────────────────────────
//  PINES  (ESP32-C6 DevKitC-1)
// ─────────────────────────────────────────
#define PIN_SDA   6
#define PIN_SCL   7

// ─────────────────────────────────────────
//  WiFi — misma red que el robot y el servidor
// ─────────────────────────────────────────
#define WIFI_SSID   "chispas"    // ← igual que el robot
#define WIFI_PASS   "alex1216"

// ─────────────────────────────────────────
//  MQTT
// ─────────────────────────────────────────
#define MQTT_BROKER    "10.184.83.19"  // IP de la PC con Docker
#define MQTT_PORT      1883
#define MQTT_CLIENT_ID "guante_sumo"

#define TOPIC_CMD      "sumo/glove/cmd"   // guante publica aquí
#define TOPIC_TELE_G   "sumo/glove/imu"   // telemetría IMU del guante

// ─────────────────────────────────────────
//  GESTOS — umbrales de inclinación (°)
// ─────────────────────────────────────────
#define DEAD_ZONE     20.0f   // por debajo → stop
#define MAX_ANGLE     60.0f   // por encima → velocidad máxima
#define VEL_MIN       80      // velocidad mínima al salir de zona muerta
#define VEL_MAX       255     // velocidad máxima

// Frecuencia de publicación MQTT
#define PUBLISH_HZ    20      // 20 Hz → cada 50 ms

// ─────────────────────────────────────────
//  WiFi SpeedTest
// ─────────────────────────────────────────
#define WIFI_TEST_INTERVAL_S   300      // Cada 5 minutos
#define WIFI_TEST_PAYLOAD_SIZE 10240    // 10KB para throughput
#define WIFI_TEST_PING_COUNT   5        // Pings para jitter
#define WIFI_TEST_SERVER       "10.184.83.19:3000"  // Backend