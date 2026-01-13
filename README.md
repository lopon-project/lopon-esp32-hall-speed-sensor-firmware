# Lopon ESP32 Hall Speed Sensor

[🇷🇺 Русский](docs/README_ru.md)

---

### Overview
Lopon is a compact speed sensor based on the ESP32-C3 and a Hall effect sensor. It transmits speed data via Bluetooth Low Energy (BLE) using the standard **Cycling Speed and Cadence (CSC)** profile. The device transmits raw pulse events, leaving filtering and calculations to the receiving device (e.g., a cycling computer or app).

### BLE Interface

| Item | UUID / Value | Description |
| :--- | :--- | :--- |
| **Device Name** | `Lopon HSS v1.0` | Name seen during scanning. |
| **CSC Service** | `0x1816` | Standard Cycling Speed and Cadence Service. |
| **CSC Measurement** | `0x2A5B` | **Notify**. Standard CSC data packet. |
| **Config Write** | `66f6197d-1bec-4e2a-9631-bd14b4cdb627` | **Write**. Custom configuration channel. |
| **Config Response** | `474032c1-116f-4614-95e9-28bc3388a1e2` | **Notify**. Response to config commands. |

### Protocol Details

#### 1. CSC Measurement (Standard)
The device sends notifications using the standard CSC format (Wheel Data only).
**UUID**: `0x2A5B`
**Packet Structure (7 bytes):**
- **Byte 0**: Flags (`0x01` indicating Wheel Data is present).
- **Bytes 1-4**: Cumulative Wheel Revolutions (`uint32`, Little Endian). *Note: This counts raw magnet pulses.*
- **Bytes 5-6**: Last Wheel Event Time (`uint16`, Little Endian). Unit: 1/1024 seconds.

#### 2. Configuration & Control
To control the device, write byte arrays to the **Config Write** characteristic.

**A. Set Pulses Per Revolution (PPR)**
*Sets the number of magnets/pulses per wheel revolution.*
- **Format**: `[0x01] [PPR_Low] [PPR_High]`
- **Example**: `01 01 00` sets PPR to 1.

**B. Commands (Start/Stop)**
*Controls the sensor operation state.*
- **Format**: `[0x02] [Command_ID]`
- **Commands**:
  - `0x01`: **Start** (Enter Active mode, enable sensor, start measurements)
  - `0x02`: **Stop** (Enter Standby mode, disable sensor)

**C. Response**
The device notifies the **Config Response** characteristic after receiving a command.
- **Value**: `0x00` (Success) or `0x01` (Error).

### Usage Workflow
1. **Connect** to the device (`Lopon HSS v1.0`).
2. **Subscribe** to notifications for **CSC Measurement** and **Config Response**.
3. (Optional) Set PPR using the Config characteristic.
4. **Send Start Command** (`02 01`) to begin data transmission.
5. Parse CSC packets to calculate speed/distance.
6. **Send Stop Command** (`02 02`) when finished to save power.


