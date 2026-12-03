#pragma once
#include <stdint.h>
// Change these to your own 2.4 GHz Wi-Fi and Mac's LAN IP.
// Leave SSID empty to test via Serial without Wi-Fi.
constexpr char WIFI_SSID[] = "";
constexpr char WIFI_PASSWORD[] = "";
constexpr char MQTT_HOST[] = "127.0.0.1";
constexpr uint16_t MQTT_PORT = 1883;
constexpr char MQTT_USER[] = "";
constexpr char MQTT_PASSWORD[] = "";

// Optional functions: keep disabled for the initial USB test.
constexpr bool AMBIENT_ENABLED = false; // ADC1 GPIO36; CdS only, not simultaneous potentiometer
// Rotate within the actual 9x8 logical region (0 or 2 only).
constexpr int MATRIX_ROTATION = 0;
static_assert(MATRIX_ROTATION == 0 || MATRIX_ROTATION == 2, "Matrix rotation must be 0 or 2");

// Optional onboard left touch pad from Lab 2. Disabled until board readings are confirmed.
constexpr bool TOUCH_CONFIRM_ENABLED = false;
constexpr unsigned TOUCH_CONFIRM_THRESHOLD = 10; // historical Lab 2 value; not universal
