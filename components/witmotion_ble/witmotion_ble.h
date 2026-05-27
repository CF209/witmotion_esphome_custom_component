#pragma once

#ifdef USE_ESP32

#include "esphome/components/ble_client/ble_client.h"
#include "esphome/components/esp32_ble_tracker/esp32_ble_tracker.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/core/component.h"

namespace espbt = esphome::esp32_ble_tracker;

namespace esphome {
namespace witmotion_ble {

class WitmotionBLESensor : public Component, public ble_client::BLEClientNode {
 public:
  void dump_config() override;

  void gattc_event_handler(esp_gattc_cb_event_t event, esp_gatt_if_t gattc_if,
                            esp_ble_gattc_cb_param_t *param) override;

  void set_accel_x(sensor::Sensor *s) { accel_x_ = s; }
  void set_accel_y(sensor::Sensor *s) { accel_y_ = s; }
  void set_accel_z(sensor::Sensor *s) { accel_z_ = s; }
  void set_gyro_x(sensor::Sensor *s) { gyro_x_ = s; }
  void set_gyro_y(sensor::Sensor *s) { gyro_y_ = s; }
  void set_gyro_z(sensor::Sensor *s) { gyro_z_ = s; }
  void set_roll(sensor::Sensor *s) { roll_ = s; }
  void set_pitch(sensor::Sensor *s) { pitch_ = s; }
  void set_yaw(sensor::Sensor *s) { yaw_ = s; }

 protected:
  void parse_packet_(const uint8_t *data, uint16_t len);

  sensor::Sensor *accel_x_{nullptr};
  sensor::Sensor *accel_y_{nullptr};
  sensor::Sensor *accel_z_{nullptr};
  sensor::Sensor *gyro_x_{nullptr};
  sensor::Sensor *gyro_y_{nullptr};
  sensor::Sensor *gyro_z_{nullptr};
  sensor::Sensor *roll_{nullptr};
  sensor::Sensor *pitch_{nullptr};
  sensor::Sensor *yaw_{nullptr};

  uint16_t char_handle_{0};
};

}  // namespace witmotion_ble
}  // namespace esphome

#endif  // USE_ESP32
