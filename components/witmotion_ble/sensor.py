import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import sensor, ble_client
from esphome.const import (
    CONF_ID,
    STATE_CLASS_MEASUREMENT,
    UNIT_DEGREES,
)

AUTO_LOAD = ["sensor"]
DEPENDENCIES = ["ble_client"]

witmotion_ble_ns = cg.esphome_ns.namespace("witmotion_ble")
WitmotionBLESensor = witmotion_ble_ns.class_(
    "WitmotionBLESensor", cg.Component, ble_client.BLEClientNode
)

CONF_ACCEL_X = "accel_x"
CONF_ACCEL_Y = "accel_y"
CONF_ACCEL_Z = "accel_z"
CONF_GYRO_X = "gyro_x"
CONF_GYRO_Y = "gyro_y"
CONF_GYRO_Z = "gyro_z"
CONF_ROLL = "roll"
CONF_PITCH = "pitch"
CONF_YAW = "yaw"

CONFIG_SCHEMA = (
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(WitmotionBLESensor),
            cv.Optional(CONF_ACCEL_X): sensor.sensor_schema(
                unit_of_measurement="g",
                accuracy_decimals=3,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_ACCEL_Y): sensor.sensor_schema(
                unit_of_measurement="g",
                accuracy_decimals=3,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_ACCEL_Z): sensor.sensor_schema(
                unit_of_measurement="g",
                accuracy_decimals=3,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_GYRO_X): sensor.sensor_schema(
                unit_of_measurement="°/s",
                accuracy_decimals=1,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_GYRO_Y): sensor.sensor_schema(
                unit_of_measurement="°/s",
                accuracy_decimals=1,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_GYRO_Z): sensor.sensor_schema(
                unit_of_measurement="°/s",
                accuracy_decimals=1,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_ROLL): sensor.sensor_schema(
                unit_of_measurement=UNIT_DEGREES,
                accuracy_decimals=2,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_PITCH): sensor.sensor_schema(
                unit_of_measurement=UNIT_DEGREES,
                accuracy_decimals=2,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_YAW): sensor.sensor_schema(
                unit_of_measurement=UNIT_DEGREES,
                accuracy_decimals=2,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
    .extend(ble_client.BLE_CLIENT_SCHEMA)
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await ble_client.register_ble_node(var, config)

    for conf_key, setter in [
        (CONF_ACCEL_X, "set_accel_x"),
        (CONF_ACCEL_Y, "set_accel_y"),
        (CONF_ACCEL_Z, "set_accel_z"),
        (CONF_GYRO_X, "set_gyro_x"),
        (CONF_GYRO_Y, "set_gyro_y"),
        (CONF_GYRO_Z, "set_gyro_z"),
        (CONF_ROLL, "set_roll"),
        (CONF_PITCH, "set_pitch"),
        (CONF_YAW, "set_yaw"),
    ]:
        if conf_key in config:
            sens = await sensor.new_sensor(config[conf_key])
            cg.add(getattr(var, setter)(sens))
