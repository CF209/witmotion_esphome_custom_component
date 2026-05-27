# ESPHome WitMotion BLE Component

An ESPHome external component for the WitMotion WT9011DCL BLE IMU sensor.

## Sensors

All sensors are optional — include only the ones you need.

| Key       | Unit  | Description                        |
|-----------|-------|------------------------------------|
| `accel_x` | g     | Acceleration X (lateral)           |
| `accel_y` | g     | Acceleration Y (forward/back)      |
| `accel_z` | g     | Acceleration Z (vertical, ~1g flat)|
| `gyro_x`  | °/s   | Angular velocity X (roll rate)     |
| `gyro_y`  | °/s   | Angular velocity Y (pitch rate)    |
| `gyro_z`  | °/s   | Angular velocity Z (yaw rate)      |
| `roll`    | °     | Roll angle                         |
| `pitch`   | °     | Pitch angle                        |
| `yaw`     | °     | Yaw angle / heading                |

Scaling assumes default sensor ranges: ±16g acceleration, ±2000°/s gyroscope.

## Usage

Add the external component and a `ble_client` entry to your ESPHome yaml. Update `mac_address` with the MAC address of your WT9011DCL sensor. This can be found using the WitMotion app or any other BLE scanner.

```yaml
external_components:
  - source: github://CF209/witmotion_esphome_custom_component
    components: [witmotion_ble]

ble_client:
  - mac_address: "XX:XX:XX:XX:XX:XX"
    id: witmotion_sensor

sensor:
  - platform: witmotion_ble
    ble_client_id: witmotion_sensor
    accel_x:
      name: "IMU Accel X"
    roll:
      name: "IMU Roll"
    pitch:
      name: "IMU Pitch"
    yaw:
      name: "IMU Yaw"
```

See `example.yaml` for a full configuration.

## Hardware

- **Sensor:** WitMotion WT9011DCL
- **MCU:** Any ESP32 variant with BLE supported by ESPHome

## Protocol

The WT9011DCL sends 20-byte BLE notification packets on characteristic `0xFFE4`
(service `0xFFE5`, non-standard base UUID `00805f9a34fb`). Packet layout:

| Bytes | Field   | Scale            |
|-------|---------|------------------|
| 0–1   | Header  | `0x55 0x61`      |
| 2–3   | Accel X | `/ 32768 * 16`   |
| 4–5   | Accel Y | `/ 32768 * 16`   |
| 6–7   | Accel Z | `/ 32768 * 16`   |
| 8–9   | Gyro X  | `/ 32768 * 2000` |
| 10–11 | Gyro Y  | `/ 32768 * 2000` |
| 12–13 | Gyro Z  | `/ 32768 * 2000` |
| 14–15 | Roll    | `/ 32768 * 180`  |
| 16–17 | Pitch   | `/ 32768 * 180`  |
| 18–19 | Yaw     | `/ 32768 * 180`  |

All values are signed 16-bit little-endian integers.
