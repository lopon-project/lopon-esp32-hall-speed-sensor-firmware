
#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <Arduino.h>

// Enable or disable Serial logging globally
static const bool ENABLE_SERIAL_LOG = true;

// Logging helpers
#define SERIAL_PRINT(...) do { if (ENABLE_SERIAL_LOG) Serial.print(__VA_ARGS__); } while(0)
#define SERIAL_PRINTLN(...) do { if (ENABLE_SERIAL_LOG) Serial.println(__VA_ARGS__); } while(0)

// Device/Service identifiers
static const char DEVICE_NAME[] = "Lopon HSS v1.0";

// Standard BLE CSC Service
static const char SERVICE_UUID[] = "1816";         // Cycling Speed and Cadence
static const char DATA_CHAR_UUID[] = "2A5B";       // CSC Measurement

// Custom Characteristics for Configuration (using 128-bit UUIDs avoids conflict)
static const char CONFIG_CHAR_UUID[] = "66f6197d-1bec-4e2a-9631-bd14b4cdb627";
static const char CONFIG_RESP_CHAR_UUID[] = "474032c1-116f-4614-95e9-28bc3388a1e2";

#endif // CONSTANTS_H
