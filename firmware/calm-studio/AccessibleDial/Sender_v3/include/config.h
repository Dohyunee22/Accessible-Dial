#pragma once
#include <stdint.h>
#include "report_hardware.h"
constexpr char WIFI_SSID[]=""; // empty = USB-only simulation
constexpr char WIFI_PASSWORD[]="";
constexpr char MQTT_HOST[]="192.0.2.1";
constexpr unsigned short MQTT_PORT=1883;
constexpr char MQTT_USER[]="";
constexpr char MQTT_PASSWORD[]="";

// Build flag in the sensor-only environment. Use only with a separately checked
// low-voltage sensor/MCU setup, without a connected motor driver or motor supply.
#ifndef DIAL_AS5600
#define DIAL_AS5600 0
#endif
constexpr int ANGLE_SDA=ReportHardware::SDA, ANGLE_SCL=ReportHardware::SCL; // preliminary report, confirm on physical module
constexpr bool ANGLE_REVERSED=false; // change only if observed direction is reversed
constexpr uint32_t ANGLE_INTERVAL_MS=20;

static_assert(ANGLE_SDA!=ANGLE_SCL,"I2C pin collision");
static_assert(ANGLE_INTERVAL_MS>0&&ANGLE_INTERVAL_MS<=100,"Invalid sensor sample interval");

// Optional context recommendation: disabled until actual relative ADC polarity and threshold are validated.
constexpr bool AMBIENT_RECOMMENDATION_ENABLED=false;
constexpr int AMBIENT_DARK_THRESHOLD=1350; // provisional midpoint of Lab 3 bright upper (800) and dark lower (1900); NOT calibrated lux
constexpr bool AMBIENT_LOW_IS_DARK=false; // Lab 3: higher ADC in darkness; confirm actual module before enabling
