#pragma once
// MESSAGE HPT_RAW_INERTIAL PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_HPT_RAW_INERTIAL 62002


typedef struct __mavlink_hpt_raw_inertial_t {
 uint64_t time_us; /*< [us] Acquisition time, monotonic microseconds since boot.*/
 uint32_t boot_id; /*<  Changes on every flight-computer boot.*/
 float std_accel_mps2_x; /*< [m/s/s] Standard accel, sensor X.*/
 float std_accel_mps2_y; /*< [m/s/s] Standard accel, sensor Y.*/
 float std_accel_mps2_z; /*< [m/s/s] Standard accel, sensor Z.*/
 float high_g_accel_mps2_x; /*< [m/s/s] High-g accel, sensor X.*/
 float high_g_accel_mps2_y; /*< [m/s/s] High-g accel, sensor Y.*/
 float high_g_accel_mps2_z; /*< [m/s/s] High-g accel, sensor Z.*/
 float gyro_radps_x; /*< [rad/s] Gyro, sensor X.*/
 float gyro_radps_y; /*< [rad/s] Gyro, sensor Y.*/
 float gyro_radps_z; /*< [rad/s] Gyro, sensor Z.*/
 uint8_t sensor_id; /*<  Physical sensor that produced the sample.*/
 uint8_t valid_fields; /*<  RawInertialSample::ValidField bits.*/
 uint8_t std_accel_saturation_axes; /*<  Saturated standard-accel axes.*/
 uint8_t high_g_accel_saturation_axes; /*<  Saturated high-g-accel axes.*/
 uint8_t gyro_saturation_axes; /*<  Saturated gyro axes.*/
 uint8_t preferred_accelerometer; /*<  Which accelerometer is more trusted.*/
} mavlink_hpt_raw_inertial_t;

#define MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN 54
#define MAVLINK_MSG_ID_HPT_RAW_INERTIAL_MIN_LEN 54
#define MAVLINK_MSG_ID_62002_LEN 54
#define MAVLINK_MSG_ID_62002_MIN_LEN 54

#define MAVLINK_MSG_ID_HPT_RAW_INERTIAL_CRC 27
#define MAVLINK_MSG_ID_62002_CRC 27



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_HPT_RAW_INERTIAL { \
    62002, \
    "HPT_RAW_INERTIAL", \
    17, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_raw_inertial_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_raw_inertial_t, time_us) }, \
         { "sensor_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 48, offsetof(mavlink_hpt_raw_inertial_t, sensor_id) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 49, offsetof(mavlink_hpt_raw_inertial_t, valid_fields) }, \
         { "std_accel_mps2_x", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_hpt_raw_inertial_t, std_accel_mps2_x) }, \
         { "std_accel_mps2_y", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_hpt_raw_inertial_t, std_accel_mps2_y) }, \
         { "std_accel_mps2_z", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_hpt_raw_inertial_t, std_accel_mps2_z) }, \
         { "high_g_accel_mps2_x", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_hpt_raw_inertial_t, high_g_accel_mps2_x) }, \
         { "high_g_accel_mps2_y", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_hpt_raw_inertial_t, high_g_accel_mps2_y) }, \
         { "high_g_accel_mps2_z", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_hpt_raw_inertial_t, high_g_accel_mps2_z) }, \
         { "gyro_radps_x", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_hpt_raw_inertial_t, gyro_radps_x) }, \
         { "gyro_radps_y", NULL, MAVLINK_TYPE_FLOAT, 0, 40, offsetof(mavlink_hpt_raw_inertial_t, gyro_radps_y) }, \
         { "gyro_radps_z", NULL, MAVLINK_TYPE_FLOAT, 0, 44, offsetof(mavlink_hpt_raw_inertial_t, gyro_radps_z) }, \
         { "std_accel_saturation_axes", NULL, MAVLINK_TYPE_UINT8_T, 0, 50, offsetof(mavlink_hpt_raw_inertial_t, std_accel_saturation_axes) }, \
         { "high_g_accel_saturation_axes", NULL, MAVLINK_TYPE_UINT8_T, 0, 51, offsetof(mavlink_hpt_raw_inertial_t, high_g_accel_saturation_axes) }, \
         { "gyro_saturation_axes", NULL, MAVLINK_TYPE_UINT8_T, 0, 52, offsetof(mavlink_hpt_raw_inertial_t, gyro_saturation_axes) }, \
         { "preferred_accelerometer", NULL, MAVLINK_TYPE_UINT8_T, 0, 53, offsetof(mavlink_hpt_raw_inertial_t, preferred_accelerometer) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_HPT_RAW_INERTIAL { \
    "HPT_RAW_INERTIAL", \
    17, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_raw_inertial_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_raw_inertial_t, time_us) }, \
         { "sensor_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 48, offsetof(mavlink_hpt_raw_inertial_t, sensor_id) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 49, offsetof(mavlink_hpt_raw_inertial_t, valid_fields) }, \
         { "std_accel_mps2_x", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_hpt_raw_inertial_t, std_accel_mps2_x) }, \
         { "std_accel_mps2_y", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_hpt_raw_inertial_t, std_accel_mps2_y) }, \
         { "std_accel_mps2_z", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_hpt_raw_inertial_t, std_accel_mps2_z) }, \
         { "high_g_accel_mps2_x", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_hpt_raw_inertial_t, high_g_accel_mps2_x) }, \
         { "high_g_accel_mps2_y", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_hpt_raw_inertial_t, high_g_accel_mps2_y) }, \
         { "high_g_accel_mps2_z", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_hpt_raw_inertial_t, high_g_accel_mps2_z) }, \
         { "gyro_radps_x", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_hpt_raw_inertial_t, gyro_radps_x) }, \
         { "gyro_radps_y", NULL, MAVLINK_TYPE_FLOAT, 0, 40, offsetof(mavlink_hpt_raw_inertial_t, gyro_radps_y) }, \
         { "gyro_radps_z", NULL, MAVLINK_TYPE_FLOAT, 0, 44, offsetof(mavlink_hpt_raw_inertial_t, gyro_radps_z) }, \
         { "std_accel_saturation_axes", NULL, MAVLINK_TYPE_UINT8_T, 0, 50, offsetof(mavlink_hpt_raw_inertial_t, std_accel_saturation_axes) }, \
         { "high_g_accel_saturation_axes", NULL, MAVLINK_TYPE_UINT8_T, 0, 51, offsetof(mavlink_hpt_raw_inertial_t, high_g_accel_saturation_axes) }, \
         { "gyro_saturation_axes", NULL, MAVLINK_TYPE_UINT8_T, 0, 52, offsetof(mavlink_hpt_raw_inertial_t, gyro_saturation_axes) }, \
         { "preferred_accelerometer", NULL, MAVLINK_TYPE_UINT8_T, 0, 53, offsetof(mavlink_hpt_raw_inertial_t, preferred_accelerometer) }, \
         } \
}
#endif

/**
 * @brief Pack a hpt_raw_inertial message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Acquisition time, monotonic microseconds since boot.
 * @param sensor_id  Physical sensor that produced the sample.
 * @param valid_fields  RawInertialSample::ValidField bits.
 * @param std_accel_mps2_x [m/s/s] Standard accel, sensor X.
 * @param std_accel_mps2_y [m/s/s] Standard accel, sensor Y.
 * @param std_accel_mps2_z [m/s/s] Standard accel, sensor Z.
 * @param high_g_accel_mps2_x [m/s/s] High-g accel, sensor X.
 * @param high_g_accel_mps2_y [m/s/s] High-g accel, sensor Y.
 * @param high_g_accel_mps2_z [m/s/s] High-g accel, sensor Z.
 * @param gyro_radps_x [rad/s] Gyro, sensor X.
 * @param gyro_radps_y [rad/s] Gyro, sensor Y.
 * @param gyro_radps_z [rad/s] Gyro, sensor Z.
 * @param std_accel_saturation_axes  Saturated standard-accel axes.
 * @param high_g_accel_saturation_axes  Saturated high-g-accel axes.
 * @param gyro_saturation_axes  Saturated gyro axes.
 * @param preferred_accelerometer  Which accelerometer is more trusted.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_raw_inertial_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float std_accel_mps2_x, float std_accel_mps2_y, float std_accel_mps2_z, float high_g_accel_mps2_x, float high_g_accel_mps2_y, float high_g_accel_mps2_z, float gyro_radps_x, float gyro_radps_y, float gyro_radps_z, uint8_t std_accel_saturation_axes, uint8_t high_g_accel_saturation_axes, uint8_t gyro_saturation_axes, uint8_t preferred_accelerometer)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, std_accel_mps2_x);
    _mav_put_float(buf, 16, std_accel_mps2_y);
    _mav_put_float(buf, 20, std_accel_mps2_z);
    _mav_put_float(buf, 24, high_g_accel_mps2_x);
    _mav_put_float(buf, 28, high_g_accel_mps2_y);
    _mav_put_float(buf, 32, high_g_accel_mps2_z);
    _mav_put_float(buf, 36, gyro_radps_x);
    _mav_put_float(buf, 40, gyro_radps_y);
    _mav_put_float(buf, 44, gyro_radps_z);
    _mav_put_uint8_t(buf, 48, sensor_id);
    _mav_put_uint8_t(buf, 49, valid_fields);
    _mav_put_uint8_t(buf, 50, std_accel_saturation_axes);
    _mav_put_uint8_t(buf, 51, high_g_accel_saturation_axes);
    _mav_put_uint8_t(buf, 52, gyro_saturation_axes);
    _mav_put_uint8_t(buf, 53, preferred_accelerometer);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN);
#else
    mavlink_hpt_raw_inertial_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.std_accel_mps2_x = std_accel_mps2_x;
    packet.std_accel_mps2_y = std_accel_mps2_y;
    packet.std_accel_mps2_z = std_accel_mps2_z;
    packet.high_g_accel_mps2_x = high_g_accel_mps2_x;
    packet.high_g_accel_mps2_y = high_g_accel_mps2_y;
    packet.high_g_accel_mps2_z = high_g_accel_mps2_z;
    packet.gyro_radps_x = gyro_radps_x;
    packet.gyro_radps_y = gyro_radps_y;
    packet.gyro_radps_z = gyro_radps_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.std_accel_saturation_axes = std_accel_saturation_axes;
    packet.high_g_accel_saturation_axes = high_g_accel_saturation_axes;
    packet.gyro_saturation_axes = gyro_saturation_axes;
    packet.preferred_accelerometer = preferred_accelerometer;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_RAW_INERTIAL;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_CRC);
}

/**
 * @brief Pack a hpt_raw_inertial message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Acquisition time, monotonic microseconds since boot.
 * @param sensor_id  Physical sensor that produced the sample.
 * @param valid_fields  RawInertialSample::ValidField bits.
 * @param std_accel_mps2_x [m/s/s] Standard accel, sensor X.
 * @param std_accel_mps2_y [m/s/s] Standard accel, sensor Y.
 * @param std_accel_mps2_z [m/s/s] Standard accel, sensor Z.
 * @param high_g_accel_mps2_x [m/s/s] High-g accel, sensor X.
 * @param high_g_accel_mps2_y [m/s/s] High-g accel, sensor Y.
 * @param high_g_accel_mps2_z [m/s/s] High-g accel, sensor Z.
 * @param gyro_radps_x [rad/s] Gyro, sensor X.
 * @param gyro_radps_y [rad/s] Gyro, sensor Y.
 * @param gyro_radps_z [rad/s] Gyro, sensor Z.
 * @param std_accel_saturation_axes  Saturated standard-accel axes.
 * @param high_g_accel_saturation_axes  Saturated high-g-accel axes.
 * @param gyro_saturation_axes  Saturated gyro axes.
 * @param preferred_accelerometer  Which accelerometer is more trusted.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_raw_inertial_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float std_accel_mps2_x, float std_accel_mps2_y, float std_accel_mps2_z, float high_g_accel_mps2_x, float high_g_accel_mps2_y, float high_g_accel_mps2_z, float gyro_radps_x, float gyro_radps_y, float gyro_radps_z, uint8_t std_accel_saturation_axes, uint8_t high_g_accel_saturation_axes, uint8_t gyro_saturation_axes, uint8_t preferred_accelerometer)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, std_accel_mps2_x);
    _mav_put_float(buf, 16, std_accel_mps2_y);
    _mav_put_float(buf, 20, std_accel_mps2_z);
    _mav_put_float(buf, 24, high_g_accel_mps2_x);
    _mav_put_float(buf, 28, high_g_accel_mps2_y);
    _mav_put_float(buf, 32, high_g_accel_mps2_z);
    _mav_put_float(buf, 36, gyro_radps_x);
    _mav_put_float(buf, 40, gyro_radps_y);
    _mav_put_float(buf, 44, gyro_radps_z);
    _mav_put_uint8_t(buf, 48, sensor_id);
    _mav_put_uint8_t(buf, 49, valid_fields);
    _mav_put_uint8_t(buf, 50, std_accel_saturation_axes);
    _mav_put_uint8_t(buf, 51, high_g_accel_saturation_axes);
    _mav_put_uint8_t(buf, 52, gyro_saturation_axes);
    _mav_put_uint8_t(buf, 53, preferred_accelerometer);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN);
#else
    mavlink_hpt_raw_inertial_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.std_accel_mps2_x = std_accel_mps2_x;
    packet.std_accel_mps2_y = std_accel_mps2_y;
    packet.std_accel_mps2_z = std_accel_mps2_z;
    packet.high_g_accel_mps2_x = high_g_accel_mps2_x;
    packet.high_g_accel_mps2_y = high_g_accel_mps2_y;
    packet.high_g_accel_mps2_z = high_g_accel_mps2_z;
    packet.gyro_radps_x = gyro_radps_x;
    packet.gyro_radps_y = gyro_radps_y;
    packet.gyro_radps_z = gyro_radps_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.std_accel_saturation_axes = std_accel_saturation_axes;
    packet.high_g_accel_saturation_axes = high_g_accel_saturation_axes;
    packet.gyro_saturation_axes = gyro_saturation_axes;
    packet.preferred_accelerometer = preferred_accelerometer;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_RAW_INERTIAL;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN);
#endif
}

/**
 * @brief Pack a hpt_raw_inertial message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Acquisition time, monotonic microseconds since boot.
 * @param sensor_id  Physical sensor that produced the sample.
 * @param valid_fields  RawInertialSample::ValidField bits.
 * @param std_accel_mps2_x [m/s/s] Standard accel, sensor X.
 * @param std_accel_mps2_y [m/s/s] Standard accel, sensor Y.
 * @param std_accel_mps2_z [m/s/s] Standard accel, sensor Z.
 * @param high_g_accel_mps2_x [m/s/s] High-g accel, sensor X.
 * @param high_g_accel_mps2_y [m/s/s] High-g accel, sensor Y.
 * @param high_g_accel_mps2_z [m/s/s] High-g accel, sensor Z.
 * @param gyro_radps_x [rad/s] Gyro, sensor X.
 * @param gyro_radps_y [rad/s] Gyro, sensor Y.
 * @param gyro_radps_z [rad/s] Gyro, sensor Z.
 * @param std_accel_saturation_axes  Saturated standard-accel axes.
 * @param high_g_accel_saturation_axes  Saturated high-g-accel axes.
 * @param gyro_saturation_axes  Saturated gyro axes.
 * @param preferred_accelerometer  Which accelerometer is more trusted.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_raw_inertial_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t boot_id,uint64_t time_us,uint8_t sensor_id,uint8_t valid_fields,float std_accel_mps2_x,float std_accel_mps2_y,float std_accel_mps2_z,float high_g_accel_mps2_x,float high_g_accel_mps2_y,float high_g_accel_mps2_z,float gyro_radps_x,float gyro_radps_y,float gyro_radps_z,uint8_t std_accel_saturation_axes,uint8_t high_g_accel_saturation_axes,uint8_t gyro_saturation_axes,uint8_t preferred_accelerometer)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, std_accel_mps2_x);
    _mav_put_float(buf, 16, std_accel_mps2_y);
    _mav_put_float(buf, 20, std_accel_mps2_z);
    _mav_put_float(buf, 24, high_g_accel_mps2_x);
    _mav_put_float(buf, 28, high_g_accel_mps2_y);
    _mav_put_float(buf, 32, high_g_accel_mps2_z);
    _mav_put_float(buf, 36, gyro_radps_x);
    _mav_put_float(buf, 40, gyro_radps_y);
    _mav_put_float(buf, 44, gyro_radps_z);
    _mav_put_uint8_t(buf, 48, sensor_id);
    _mav_put_uint8_t(buf, 49, valid_fields);
    _mav_put_uint8_t(buf, 50, std_accel_saturation_axes);
    _mav_put_uint8_t(buf, 51, high_g_accel_saturation_axes);
    _mav_put_uint8_t(buf, 52, gyro_saturation_axes);
    _mav_put_uint8_t(buf, 53, preferred_accelerometer);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN);
#else
    mavlink_hpt_raw_inertial_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.std_accel_mps2_x = std_accel_mps2_x;
    packet.std_accel_mps2_y = std_accel_mps2_y;
    packet.std_accel_mps2_z = std_accel_mps2_z;
    packet.high_g_accel_mps2_x = high_g_accel_mps2_x;
    packet.high_g_accel_mps2_y = high_g_accel_mps2_y;
    packet.high_g_accel_mps2_z = high_g_accel_mps2_z;
    packet.gyro_radps_x = gyro_radps_x;
    packet.gyro_radps_y = gyro_radps_y;
    packet.gyro_radps_z = gyro_radps_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.std_accel_saturation_axes = std_accel_saturation_axes;
    packet.high_g_accel_saturation_axes = high_g_accel_saturation_axes;
    packet.gyro_saturation_axes = gyro_saturation_axes;
    packet.preferred_accelerometer = preferred_accelerometer;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_RAW_INERTIAL;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_CRC);
}

/**
 * @brief Encode a hpt_raw_inertial struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param hpt_raw_inertial C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_raw_inertial_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_hpt_raw_inertial_t* hpt_raw_inertial)
{
    return mavlink_msg_hpt_raw_inertial_pack(system_id, component_id, msg, hpt_raw_inertial->boot_id, hpt_raw_inertial->time_us, hpt_raw_inertial->sensor_id, hpt_raw_inertial->valid_fields, hpt_raw_inertial->std_accel_mps2_x, hpt_raw_inertial->std_accel_mps2_y, hpt_raw_inertial->std_accel_mps2_z, hpt_raw_inertial->high_g_accel_mps2_x, hpt_raw_inertial->high_g_accel_mps2_y, hpt_raw_inertial->high_g_accel_mps2_z, hpt_raw_inertial->gyro_radps_x, hpt_raw_inertial->gyro_radps_y, hpt_raw_inertial->gyro_radps_z, hpt_raw_inertial->std_accel_saturation_axes, hpt_raw_inertial->high_g_accel_saturation_axes, hpt_raw_inertial->gyro_saturation_axes, hpt_raw_inertial->preferred_accelerometer);
}

/**
 * @brief Encode a hpt_raw_inertial struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param hpt_raw_inertial C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_raw_inertial_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_hpt_raw_inertial_t* hpt_raw_inertial)
{
    return mavlink_msg_hpt_raw_inertial_pack_chan(system_id, component_id, chan, msg, hpt_raw_inertial->boot_id, hpt_raw_inertial->time_us, hpt_raw_inertial->sensor_id, hpt_raw_inertial->valid_fields, hpt_raw_inertial->std_accel_mps2_x, hpt_raw_inertial->std_accel_mps2_y, hpt_raw_inertial->std_accel_mps2_z, hpt_raw_inertial->high_g_accel_mps2_x, hpt_raw_inertial->high_g_accel_mps2_y, hpt_raw_inertial->high_g_accel_mps2_z, hpt_raw_inertial->gyro_radps_x, hpt_raw_inertial->gyro_radps_y, hpt_raw_inertial->gyro_radps_z, hpt_raw_inertial->std_accel_saturation_axes, hpt_raw_inertial->high_g_accel_saturation_axes, hpt_raw_inertial->gyro_saturation_axes, hpt_raw_inertial->preferred_accelerometer);
}

/**
 * @brief Encode a hpt_raw_inertial struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param hpt_raw_inertial C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_raw_inertial_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_hpt_raw_inertial_t* hpt_raw_inertial)
{
    return mavlink_msg_hpt_raw_inertial_pack_status(system_id, component_id, _status, msg,  hpt_raw_inertial->boot_id, hpt_raw_inertial->time_us, hpt_raw_inertial->sensor_id, hpt_raw_inertial->valid_fields, hpt_raw_inertial->std_accel_mps2_x, hpt_raw_inertial->std_accel_mps2_y, hpt_raw_inertial->std_accel_mps2_z, hpt_raw_inertial->high_g_accel_mps2_x, hpt_raw_inertial->high_g_accel_mps2_y, hpt_raw_inertial->high_g_accel_mps2_z, hpt_raw_inertial->gyro_radps_x, hpt_raw_inertial->gyro_radps_y, hpt_raw_inertial->gyro_radps_z, hpt_raw_inertial->std_accel_saturation_axes, hpt_raw_inertial->high_g_accel_saturation_axes, hpt_raw_inertial->gyro_saturation_axes, hpt_raw_inertial->preferred_accelerometer);
}

/**
 * @brief Send a hpt_raw_inertial message
 * @param chan MAVLink channel to send the message
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Acquisition time, monotonic microseconds since boot.
 * @param sensor_id  Physical sensor that produced the sample.
 * @param valid_fields  RawInertialSample::ValidField bits.
 * @param std_accel_mps2_x [m/s/s] Standard accel, sensor X.
 * @param std_accel_mps2_y [m/s/s] Standard accel, sensor Y.
 * @param std_accel_mps2_z [m/s/s] Standard accel, sensor Z.
 * @param high_g_accel_mps2_x [m/s/s] High-g accel, sensor X.
 * @param high_g_accel_mps2_y [m/s/s] High-g accel, sensor Y.
 * @param high_g_accel_mps2_z [m/s/s] High-g accel, sensor Z.
 * @param gyro_radps_x [rad/s] Gyro, sensor X.
 * @param gyro_radps_y [rad/s] Gyro, sensor Y.
 * @param gyro_radps_z [rad/s] Gyro, sensor Z.
 * @param std_accel_saturation_axes  Saturated standard-accel axes.
 * @param high_g_accel_saturation_axes  Saturated high-g-accel axes.
 * @param gyro_saturation_axes  Saturated gyro axes.
 * @param preferred_accelerometer  Which accelerometer is more trusted.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_hpt_raw_inertial_send(mavlink_channel_t chan, uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float std_accel_mps2_x, float std_accel_mps2_y, float std_accel_mps2_z, float high_g_accel_mps2_x, float high_g_accel_mps2_y, float high_g_accel_mps2_z, float gyro_radps_x, float gyro_radps_y, float gyro_radps_z, uint8_t std_accel_saturation_axes, uint8_t high_g_accel_saturation_axes, uint8_t gyro_saturation_axes, uint8_t preferred_accelerometer)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, std_accel_mps2_x);
    _mav_put_float(buf, 16, std_accel_mps2_y);
    _mav_put_float(buf, 20, std_accel_mps2_z);
    _mav_put_float(buf, 24, high_g_accel_mps2_x);
    _mav_put_float(buf, 28, high_g_accel_mps2_y);
    _mav_put_float(buf, 32, high_g_accel_mps2_z);
    _mav_put_float(buf, 36, gyro_radps_x);
    _mav_put_float(buf, 40, gyro_radps_y);
    _mav_put_float(buf, 44, gyro_radps_z);
    _mav_put_uint8_t(buf, 48, sensor_id);
    _mav_put_uint8_t(buf, 49, valid_fields);
    _mav_put_uint8_t(buf, 50, std_accel_saturation_axes);
    _mav_put_uint8_t(buf, 51, high_g_accel_saturation_axes);
    _mav_put_uint8_t(buf, 52, gyro_saturation_axes);
    _mav_put_uint8_t(buf, 53, preferred_accelerometer);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_RAW_INERTIAL, buf, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_CRC);
#else
    mavlink_hpt_raw_inertial_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.std_accel_mps2_x = std_accel_mps2_x;
    packet.std_accel_mps2_y = std_accel_mps2_y;
    packet.std_accel_mps2_z = std_accel_mps2_z;
    packet.high_g_accel_mps2_x = high_g_accel_mps2_x;
    packet.high_g_accel_mps2_y = high_g_accel_mps2_y;
    packet.high_g_accel_mps2_z = high_g_accel_mps2_z;
    packet.gyro_radps_x = gyro_radps_x;
    packet.gyro_radps_y = gyro_radps_y;
    packet.gyro_radps_z = gyro_radps_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.std_accel_saturation_axes = std_accel_saturation_axes;
    packet.high_g_accel_saturation_axes = high_g_accel_saturation_axes;
    packet.gyro_saturation_axes = gyro_saturation_axes;
    packet.preferred_accelerometer = preferred_accelerometer;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_RAW_INERTIAL, (const char *)&packet, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_CRC);
#endif
}

/**
 * @brief Send a hpt_raw_inertial message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_hpt_raw_inertial_send_struct(mavlink_channel_t chan, const mavlink_hpt_raw_inertial_t* hpt_raw_inertial)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_hpt_raw_inertial_send(chan, hpt_raw_inertial->boot_id, hpt_raw_inertial->time_us, hpt_raw_inertial->sensor_id, hpt_raw_inertial->valid_fields, hpt_raw_inertial->std_accel_mps2_x, hpt_raw_inertial->std_accel_mps2_y, hpt_raw_inertial->std_accel_mps2_z, hpt_raw_inertial->high_g_accel_mps2_x, hpt_raw_inertial->high_g_accel_mps2_y, hpt_raw_inertial->high_g_accel_mps2_z, hpt_raw_inertial->gyro_radps_x, hpt_raw_inertial->gyro_radps_y, hpt_raw_inertial->gyro_radps_z, hpt_raw_inertial->std_accel_saturation_axes, hpt_raw_inertial->high_g_accel_saturation_axes, hpt_raw_inertial->gyro_saturation_axes, hpt_raw_inertial->preferred_accelerometer);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_RAW_INERTIAL, (const char *)hpt_raw_inertial, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_CRC);
#endif
}

#if MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_hpt_raw_inertial_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float std_accel_mps2_x, float std_accel_mps2_y, float std_accel_mps2_z, float high_g_accel_mps2_x, float high_g_accel_mps2_y, float high_g_accel_mps2_z, float gyro_radps_x, float gyro_radps_y, float gyro_radps_z, uint8_t std_accel_saturation_axes, uint8_t high_g_accel_saturation_axes, uint8_t gyro_saturation_axes, uint8_t preferred_accelerometer)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, std_accel_mps2_x);
    _mav_put_float(buf, 16, std_accel_mps2_y);
    _mav_put_float(buf, 20, std_accel_mps2_z);
    _mav_put_float(buf, 24, high_g_accel_mps2_x);
    _mav_put_float(buf, 28, high_g_accel_mps2_y);
    _mav_put_float(buf, 32, high_g_accel_mps2_z);
    _mav_put_float(buf, 36, gyro_radps_x);
    _mav_put_float(buf, 40, gyro_radps_y);
    _mav_put_float(buf, 44, gyro_radps_z);
    _mav_put_uint8_t(buf, 48, sensor_id);
    _mav_put_uint8_t(buf, 49, valid_fields);
    _mav_put_uint8_t(buf, 50, std_accel_saturation_axes);
    _mav_put_uint8_t(buf, 51, high_g_accel_saturation_axes);
    _mav_put_uint8_t(buf, 52, gyro_saturation_axes);
    _mav_put_uint8_t(buf, 53, preferred_accelerometer);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_RAW_INERTIAL, buf, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_CRC);
#else
    mavlink_hpt_raw_inertial_t *packet = (mavlink_hpt_raw_inertial_t *)msgbuf;
    packet->time_us = time_us;
    packet->boot_id = boot_id;
    packet->std_accel_mps2_x = std_accel_mps2_x;
    packet->std_accel_mps2_y = std_accel_mps2_y;
    packet->std_accel_mps2_z = std_accel_mps2_z;
    packet->high_g_accel_mps2_x = high_g_accel_mps2_x;
    packet->high_g_accel_mps2_y = high_g_accel_mps2_y;
    packet->high_g_accel_mps2_z = high_g_accel_mps2_z;
    packet->gyro_radps_x = gyro_radps_x;
    packet->gyro_radps_y = gyro_radps_y;
    packet->gyro_radps_z = gyro_radps_z;
    packet->sensor_id = sensor_id;
    packet->valid_fields = valid_fields;
    packet->std_accel_saturation_axes = std_accel_saturation_axes;
    packet->high_g_accel_saturation_axes = high_g_accel_saturation_axes;
    packet->gyro_saturation_axes = gyro_saturation_axes;
    packet->preferred_accelerometer = preferred_accelerometer;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_RAW_INERTIAL, (const char *)packet, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_CRC);
#endif
}
#endif

#endif

// MESSAGE HPT_RAW_INERTIAL UNPACKING


/**
 * @brief Get field boot_id from hpt_raw_inertial message
 *
 * @return  Changes on every flight-computer boot.
 */
static inline uint32_t mavlink_msg_hpt_raw_inertial_get_boot_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  8);
}

/**
 * @brief Get field time_us from hpt_raw_inertial message
 *
 * @return [us] Acquisition time, monotonic microseconds since boot.
 */
static inline uint64_t mavlink_msg_hpt_raw_inertial_get_time_us(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  0);
}

/**
 * @brief Get field sensor_id from hpt_raw_inertial message
 *
 * @return  Physical sensor that produced the sample.
 */
static inline uint8_t mavlink_msg_hpt_raw_inertial_get_sensor_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  48);
}

/**
 * @brief Get field valid_fields from hpt_raw_inertial message
 *
 * @return  RawInertialSample::ValidField bits.
 */
static inline uint8_t mavlink_msg_hpt_raw_inertial_get_valid_fields(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  49);
}

/**
 * @brief Get field std_accel_mps2_x from hpt_raw_inertial message
 *
 * @return [m/s/s] Standard accel, sensor X.
 */
static inline float mavlink_msg_hpt_raw_inertial_get_std_accel_mps2_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field std_accel_mps2_y from hpt_raw_inertial message
 *
 * @return [m/s/s] Standard accel, sensor Y.
 */
static inline float mavlink_msg_hpt_raw_inertial_get_std_accel_mps2_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field std_accel_mps2_z from hpt_raw_inertial message
 *
 * @return [m/s/s] Standard accel, sensor Z.
 */
static inline float mavlink_msg_hpt_raw_inertial_get_std_accel_mps2_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Get field high_g_accel_mps2_x from hpt_raw_inertial message
 *
 * @return [m/s/s] High-g accel, sensor X.
 */
static inline float mavlink_msg_hpt_raw_inertial_get_high_g_accel_mps2_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  24);
}

/**
 * @brief Get field high_g_accel_mps2_y from hpt_raw_inertial message
 *
 * @return [m/s/s] High-g accel, sensor Y.
 */
static inline float mavlink_msg_hpt_raw_inertial_get_high_g_accel_mps2_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  28);
}

/**
 * @brief Get field high_g_accel_mps2_z from hpt_raw_inertial message
 *
 * @return [m/s/s] High-g accel, sensor Z.
 */
static inline float mavlink_msg_hpt_raw_inertial_get_high_g_accel_mps2_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  32);
}

/**
 * @brief Get field gyro_radps_x from hpt_raw_inertial message
 *
 * @return [rad/s] Gyro, sensor X.
 */
static inline float mavlink_msg_hpt_raw_inertial_get_gyro_radps_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  36);
}

/**
 * @brief Get field gyro_radps_y from hpt_raw_inertial message
 *
 * @return [rad/s] Gyro, sensor Y.
 */
static inline float mavlink_msg_hpt_raw_inertial_get_gyro_radps_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  40);
}

/**
 * @brief Get field gyro_radps_z from hpt_raw_inertial message
 *
 * @return [rad/s] Gyro, sensor Z.
 */
static inline float mavlink_msg_hpt_raw_inertial_get_gyro_radps_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  44);
}

/**
 * @brief Get field std_accel_saturation_axes from hpt_raw_inertial message
 *
 * @return  Saturated standard-accel axes.
 */
static inline uint8_t mavlink_msg_hpt_raw_inertial_get_std_accel_saturation_axes(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  50);
}

/**
 * @brief Get field high_g_accel_saturation_axes from hpt_raw_inertial message
 *
 * @return  Saturated high-g-accel axes.
 */
static inline uint8_t mavlink_msg_hpt_raw_inertial_get_high_g_accel_saturation_axes(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  51);
}

/**
 * @brief Get field gyro_saturation_axes from hpt_raw_inertial message
 *
 * @return  Saturated gyro axes.
 */
static inline uint8_t mavlink_msg_hpt_raw_inertial_get_gyro_saturation_axes(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  52);
}

/**
 * @brief Get field preferred_accelerometer from hpt_raw_inertial message
 *
 * @return  Which accelerometer is more trusted.
 */
static inline uint8_t mavlink_msg_hpt_raw_inertial_get_preferred_accelerometer(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  53);
}

/**
 * @brief Decode a hpt_raw_inertial message into a struct
 *
 * @param msg The message to decode
 * @param hpt_raw_inertial C-struct to decode the message contents into
 */
static inline void mavlink_msg_hpt_raw_inertial_decode(const mavlink_message_t* msg, mavlink_hpt_raw_inertial_t* hpt_raw_inertial)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    hpt_raw_inertial->time_us = mavlink_msg_hpt_raw_inertial_get_time_us(msg);
    hpt_raw_inertial->boot_id = mavlink_msg_hpt_raw_inertial_get_boot_id(msg);
    hpt_raw_inertial->std_accel_mps2_x = mavlink_msg_hpt_raw_inertial_get_std_accel_mps2_x(msg);
    hpt_raw_inertial->std_accel_mps2_y = mavlink_msg_hpt_raw_inertial_get_std_accel_mps2_y(msg);
    hpt_raw_inertial->std_accel_mps2_z = mavlink_msg_hpt_raw_inertial_get_std_accel_mps2_z(msg);
    hpt_raw_inertial->high_g_accel_mps2_x = mavlink_msg_hpt_raw_inertial_get_high_g_accel_mps2_x(msg);
    hpt_raw_inertial->high_g_accel_mps2_y = mavlink_msg_hpt_raw_inertial_get_high_g_accel_mps2_y(msg);
    hpt_raw_inertial->high_g_accel_mps2_z = mavlink_msg_hpt_raw_inertial_get_high_g_accel_mps2_z(msg);
    hpt_raw_inertial->gyro_radps_x = mavlink_msg_hpt_raw_inertial_get_gyro_radps_x(msg);
    hpt_raw_inertial->gyro_radps_y = mavlink_msg_hpt_raw_inertial_get_gyro_radps_y(msg);
    hpt_raw_inertial->gyro_radps_z = mavlink_msg_hpt_raw_inertial_get_gyro_radps_z(msg);
    hpt_raw_inertial->sensor_id = mavlink_msg_hpt_raw_inertial_get_sensor_id(msg);
    hpt_raw_inertial->valid_fields = mavlink_msg_hpt_raw_inertial_get_valid_fields(msg);
    hpt_raw_inertial->std_accel_saturation_axes = mavlink_msg_hpt_raw_inertial_get_std_accel_saturation_axes(msg);
    hpt_raw_inertial->high_g_accel_saturation_axes = mavlink_msg_hpt_raw_inertial_get_high_g_accel_saturation_axes(msg);
    hpt_raw_inertial->gyro_saturation_axes = mavlink_msg_hpt_raw_inertial_get_gyro_saturation_axes(msg);
    hpt_raw_inertial->preferred_accelerometer = mavlink_msg_hpt_raw_inertial_get_preferred_accelerometer(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN? msg->len : MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN;
        memset(hpt_raw_inertial, 0, MAVLINK_MSG_ID_HPT_RAW_INERTIAL_LEN);
    memcpy(hpt_raw_inertial, _MAV_PAYLOAD(msg), len);
#endif
}
