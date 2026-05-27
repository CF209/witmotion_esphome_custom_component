#include "witmotion_ble.h"
#include "esphome/core/log.h"

#ifdef USE_ESP32

namespace esphome {
namespace witmotion_ble {

static const char *const TAG = "witmotion_ble";

// Service UUID: 0000ffe5-0000-1000-8000-00805f9a34fb (little-endian)
static const uint8_t SERVICE_UUID_BYTES[16] = {
    0xfb, 0x34, 0x9a, 0x5f, 0x80, 0x00, 0x00, 0x80,
    0x00, 0x10, 0x00, 0x00, 0xe5, 0xff, 0x00, 0x00};

// Characteristic UUID: 0000ffe4-0000-1000-8000-00805f9a34fb (little-endian)
static const uint8_t CHAR_UUID_BYTES[16] = {
    0xfb, 0x34, 0x9a, 0x5f, 0x80, 0x00, 0x00, 0x80,
    0x00, 0x10, 0x00, 0x00, 0xe4, 0xff, 0x00, 0x00};

void WitmotionBLESensor::dump_config() {
  ESP_LOGCONFIG(TAG, "WitMotion BLE Sensor:");
  ESP_LOGCONFIG(TAG, "  MAC Address: %s", this->parent_->address_str().c_str());
  LOG_SENSOR("  ", "Accel X", this->accel_x_);
  LOG_SENSOR("  ", "Accel Y", this->accel_y_);
  LOG_SENSOR("  ", "Accel Z", this->accel_z_);
  LOG_SENSOR("  ", "Gyro X", this->gyro_x_);
  LOG_SENSOR("  ", "Gyro Y", this->gyro_y_);
  LOG_SENSOR("  ", "Gyro Z", this->gyro_z_);
  LOG_SENSOR("  ", "Roll", this->roll_);
  LOG_SENSOR("  ", "Pitch", this->pitch_);
  LOG_SENSOR("  ", "Yaw", this->yaw_);
}

void WitmotionBLESensor::gattc_event_handler(esp_gattc_cb_event_t event,
                                               esp_gatt_if_t gattc_if,
                                               esp_ble_gattc_cb_param_t *param) {
  switch (event) {
    case ESP_GATTC_OPEN_EVT:
      if (param->open.status == ESP_GATT_OK) {
        ESP_LOGI(TAG, "Connected to WitMotion sensor");
        this->node_state = espbt::ClientState::ESTABLISHED;
      } else {
        ESP_LOGW(TAG, "Connection failed, status=%d", param->open.status);
      }
      break;

    case ESP_GATTC_SEARCH_CMPL_EVT: {
      auto service_uuid = espbt::ESPBTUUID::from_raw(SERVICE_UUID_BYTES);
      auto char_uuid = espbt::ESPBTUUID::from_raw(CHAR_UUID_BYTES);
      auto *chr = this->parent_->get_characteristic(service_uuid, char_uuid);
      if (chr == nullptr) {
        ESP_LOGE(TAG, "Characteristic not found — verify service/characteristic UUIDs");
        this->status_set_warning();
        break;
      }
      this->char_handle_ = chr->handle;
      auto status = esp_ble_gattc_register_for_notify(
          this->parent_->get_gattc_if(), this->parent_->get_remote_bda(),
          this->char_handle_);
      if (status != ESP_GATT_OK) {
        ESP_LOGE(TAG, "Failed to register for notifications, status=%d", status);
      }
      break;
    }

    case ESP_GATTC_REG_FOR_NOTIFY_EVT:
      if (param->reg_for_notify.status != ESP_GATT_OK) {
        ESP_LOGE(TAG, "Notification registration failed, status=%d",
                 param->reg_for_notify.status);
      } else {
        ESP_LOGD(TAG, "Notifications enabled");
      }
      break;

    case ESP_GATTC_NOTIFY_EVT:
      if (param->notify.handle == this->char_handle_) {
        this->parse_packet_(param->notify.value, param->notify.value_len);
      }
      break;

    case ESP_GATTC_DISCONNECT_EVT:
      ESP_LOGI(TAG, "Disconnected from WitMotion sensor");
      this->char_handle_ = 0;
      this->node_state = espbt::ClientState::IDLE;
      break;

    default:
      break;
  }
}

void WitmotionBLESensor::parse_packet_(const uint8_t *data, uint16_t len) {
  ESP_LOG_BUFFER_HEX_LEVEL(TAG, data, len, ESP_LOG_VERBOSE);
  if (len < 20 ) {
    ESP_LOGW(TAG, "Invalid data length=%u", len);
    return;
  }
  if (data[0] != 0x55 || data[1] != 0x61) {
    ESP_LOGW(TAG, "Invalid data header data[0]=%u data[1]=%u", data[0], data[1]);
    return;
  }

  auto i16 = [&](int offset) -> int16_t {
    return (int16_t)(data[offset] | (data[offset + 1] << 8));
  };

  if (accel_x_) accel_x_->publish_state(i16(2)  / 32768.0f * 16.0f);
  if (accel_y_) accel_y_->publish_state(i16(4)  / 32768.0f * 16.0f);
  if (accel_z_) accel_z_->publish_state(i16(6)  / 32768.0f * 16.0f);
  if (gyro_x_)  gyro_x_->publish_state(i16(8)   / 32768.0f * 2000.0f);
  if (gyro_y_)  gyro_y_->publish_state(i16(10)  / 32768.0f * 2000.0f);
  if (gyro_z_)  gyro_z_->publish_state(i16(12)  / 32768.0f * 2000.0f);
  if (roll_)    roll_->publish_state(i16(14)     / 32768.0f * 180.0f);
  if (pitch_)   pitch_->publish_state(i16(16)    / 32768.0f * 180.0f);
  if (yaw_)     yaw_->publish_state(i16(18)      / 32768.0f * 180.0f);
}

}  // namespace witmotion_ble
}  // namespace esphome

#endif  // USE_ESP32
