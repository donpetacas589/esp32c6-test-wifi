#pragma once
#include <Arduino.h>

typedef struct {
    float rssi;
    float latency_ms;
    float throughput_mbps;
    float jitter_ms;
    uint32_t messages_per_sec;
    unsigned long timestamp;
} WiFiMetrics;

void wifi_speedtest_init();
void wifi_speedtest_loop();
void wifi_speedtest_increment_mqtt_count();
WiFiMetrics wifi_speedtest_get_last_metrics();
bool wifi_speedtest_is_testing();
