#pragma once
// MESSAGE HPT_INERTIAL PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_HPT_INERTIAL 62003


typedef struct __mavlink_hpt_inertial_t {
 uint64_t time_us; /*< [us] Original collection-cycle time, microseconds since boot.*/
 uint32_t boot_id; /*<  Changes on every flight-computer boot.*/
 float specific_force_body_mps2_x; /*< [m/s/s] Specific force, body X.*/
 float specific_force_body_mps2_y; /*< [m/s/s] Specific force, body Y.*/
 float specific_force_body_mps2_z; /*< [m/s/s] Specific force, body Z.*/
 float angular_rate_radps_x; /*< [rad/s] Angular rate, body X.*/
 float angular_rate_radps_y; /*< [rad/s] Angular rate, body Y.*/
 float angular_rate_radps_z; /*< [rad/s] Angular rate, body Z.*/
 uint8_t sensor_id; /*<  Physical sensor that produced the sample.*/
 uint8_t valid_fields; /*<  InertialMeasurement::ValidField bits.*/
 uint8_t specific_force_saturation_axes; /*<  Saturated axes.*/
 uint8_t angular_rate_saturation_axes; /*<  Saturated axes.*/
} mavlink_hpt_inertial_t;

#define MAVLINK_MSG_ID_HPT_INERTIAL_LEN 40
#define MAVLINK_MSG_ID_HPT_INERTIAL_MIN_LEN 40
#define MAVLINK_MSG_ID_62003_LEN 40
#define MAVLINK_MSG_ID_62003_MIN_LEN 40

#define MAVLINK_MSG_ID_HPT_INERTIAL_CRC 174
#define MAVLINK_MSG_ID_62003_CRC 174



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_HPT_INERTIAL { \
    62003, \
    "HPT_INERTIAL", \
    12, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_inertial_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_inertial_t, time_us) }, \
         { "sensor_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 36, offsetof(mavlink_hpt_inertial_t, sensor_id) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 37, offsetof(mavlink_hpt_inertial_t, valid_fields) }, \
         { "specific_force_body_mps2_x", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_hpt_inertial_t, specific_force_body_mps2_x) }, \
         { "specific_force_body_mps2_y", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_hpt_inertial_t, specific_force_body_mps2_y) }, \
         { "specific_force_body_mps2_z", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_hpt_inertial_t, specific_force_body_mps2_z) }, \
         { "angular_rate_radps_x", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_hpt_inertial_t, angular_rate_radps_x) }, \
         { "angular_rate_radps_y", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_hpt_inertial_t, angular_rate_radps_y) }, \
         { "angular_rate_radps_z", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_hpt_inertial_t, angular_rate_radps_z) }, \
         { "specific_force_saturation_axes", NULL, MAVLINK_TYPE_UINT8_T, 0, 38, offsetof(mavlink_hpt_inertial_t, specific_force_saturation_axes) }, \
         { "angular_rate_saturation_axes", NULL, MAVLINK_TYPE_UINT8_T, 0, 39, offsetof(mavlink_hpt_inertial_t, angular_rate_saturation_axes) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_HPT_INERTIAL { \
    "HPT_INERTIAL", \
    12, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_inertial_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_inertial_t, time_us) }, \
         { "sensor_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 36, offsetof(mavlink_hpt_inertial_t, sensor_id) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 37, offsetof(mavlink_hpt_inertial_t, valid_fields) }, \
         { "specific_force_body_mps2_x", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_hpt_inertial_t, specific_force_body_mps2_x) }, \
         { "specific_force_body_mps2_y", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_hpt_inertial_t, specific_force_body_mps2_y) }, \
         { "specific_force_body_mps2_z", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_hpt_inertial_t, specific_force_body_mps2_z) }, \
         { "angular_rate_radps_x", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_hpt_inertial_t, angular_rate_radps_x) }, \
         { "angular_rate_radps_y", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_hpt_inertial_t, angular_rate_radps_y) }, \
         { "angular_rate_radps_z", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_hpt_inertial_t, angular_rate_radps_z) }, \
         { "specific_force_saturation_axes", NULL, MAVLINK_TYPE_UINT8_T, 0, 38, offsetof(mavlink_hpt_inertial_t, specific_force_saturation_axes) }, \
         { "angular_rate_saturation_axes", NULL, MAVLINK_TYPE_UINT8_T, 0, 39, offsetof(mavlink_hpt_inertial_t, angular_rate_saturation_axes) }, \
         } \
}
#endif

/**
 * @brief Pack a hpt_inertial message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Original collection-cycle time, microseconds since boot.
 * @param sensor_id  Physical sensor that produced the sample.
 * @param valid_fields  InertialMeasurement::ValidField bits.
 * @param specific_force_body_mps2_x [m/s/s] Specific force, body X.
 * @param specific_force_body_mps2_y [m/s/s] Specific force, body Y.
 * @param specific_force_body_mps2_z [m/s/s] Specific force, body Z.
 * @param angular_rate_radps_x [rad/s] Angular rate, body X.
 * @param angular_rate_radps_y [rad/s] Angular rate, body Y.
 * @param angular_rate_radps_z [rad/s] Angular rate, body Z.
 * @param specific_force_saturation_axes  Saturated axes.
 * @param angular_rate_saturation_axes  Saturated axes.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_inertial_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float specific_force_body_mps2_x, float specific_force_body_mps2_y, float specific_force_body_mps2_z, float angular_rate_radps_x, float angular_rate_radps_y, float angular_rate_radps_z, uint8_t specific_force_saturation_axes, uint8_t angular_rate_saturation_axes)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_INERTIAL_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, specific_force_body_mps2_x);
    _mav_put_float(buf, 16, specific_force_body_mps2_y);
    _mav_put_float(buf, 20, specific_force_body_mps2_z);
    _mav_put_float(buf, 24, angular_rate_radps_x);
    _mav_put_float(buf, 28, angular_rate_radps_y);
    _mav_put_float(buf, 32, angular_rate_radps_z);
    _mav_put_uint8_t(buf, 36, sensor_id);
    _mav_put_uint8_t(buf, 37, valid_fields);
    _mav_put_uint8_t(buf, 38, specific_force_saturation_axes);
    _mav_put_uint8_t(buf, 39, angular_rate_saturation_axes);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_INERTIAL_LEN);
#else
    mavlink_hpt_inertial_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.specific_force_body_mps2_x = specific_force_body_mps2_x;
    packet.specific_force_body_mps2_y = specific_force_body_mps2_y;
    packet.specific_force_body_mps2_z = specific_force_body_mps2_z;
    packet.angular_rate_radps_x = angular_rate_radps_x;
    packet.angular_rate_radps_y = angular_rate_radps_y;
    packet.angular_rate_radps_z = angular_rate_radps_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.specific_force_saturation_axes = specific_force_saturation_axes;
    packet.angular_rate_saturation_axes = angular_rate_saturation_axes;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_INERTIAL_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_INERTIAL;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_HPT_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_CRC);
}

/**
 * @brief Pack a hpt_inertial message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Original collection-cycle time, microseconds since boot.
 * @param sensor_id  Physical sensor that produced the sample.
 * @param valid_fields  InertialMeasurement::ValidField bits.
 * @param specific_force_body_mps2_x [m/s/s] Specific force, body X.
 * @param specific_force_body_mps2_y [m/s/s] Specific force, body Y.
 * @param specific_force_body_mps2_z [m/s/s] Specific force, body Z.
 * @param angular_rate_radps_x [rad/s] Angular rate, body X.
 * @param angular_rate_radps_y [rad/s] Angular rate, body Y.
 * @param angular_rate_radps_z [rad/s] Angular rate, body Z.
 * @param specific_force_saturation_axes  Saturated axes.
 * @param angular_rate_saturation_axes  Saturated axes.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_inertial_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float specific_force_body_mps2_x, float specific_force_body_mps2_y, float specific_force_body_mps2_z, float angular_rate_radps_x, float angular_rate_radps_y, float angular_rate_radps_z, uint8_t specific_force_saturation_axes, uint8_t angular_rate_saturation_axes)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_INERTIAL_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, specific_force_body_mps2_x);
    _mav_put_float(buf, 16, specific_force_body_mps2_y);
    _mav_put_float(buf, 20, specific_force_body_mps2_z);
    _mav_put_float(buf, 24, angular_rate_radps_x);
    _mav_put_float(buf, 28, angular_rate_radps_y);
    _mav_put_float(buf, 32, angular_rate_radps_z);
    _mav_put_uint8_t(buf, 36, sensor_id);
    _mav_put_uint8_t(buf, 37, valid_fields);
    _mav_put_uint8_t(buf, 38, specific_force_saturation_axes);
    _mav_put_uint8_t(buf, 39, angular_rate_saturation_axes);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_INERTIAL_LEN);
#else
    mavlink_hpt_inertial_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.specific_force_body_mps2_x = specific_force_body_mps2_x;
    packet.specific_force_body_mps2_y = specific_force_body_mps2_y;
    packet.specific_force_body_mps2_z = specific_force_body_mps2_z;
    packet.angular_rate_radps_x = angular_rate_radps_x;
    packet.angular_rate_radps_y = angular_rate_radps_y;
    packet.angular_rate_radps_z = angular_rate_radps_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.specific_force_saturation_axes = specific_force_saturation_axes;
    packet.angular_rate_saturation_axes = angular_rate_saturation_axes;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_INERTIAL_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_INERTIAL;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_LEN);
#endif
}

/**
 * @brief Pack a hpt_inertial message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Original collection-cycle time, microseconds since boot.
 * @param sensor_id  Physical sensor that produced the sample.
 * @param valid_fields  InertialMeasurement::ValidField bits.
 * @param specific_force_body_mps2_x [m/s/s] Specific force, body X.
 * @param specific_force_body_mps2_y [m/s/s] Specific force, body Y.
 * @param specific_force_body_mps2_z [m/s/s] Specific force, body Z.
 * @param angular_rate_radps_x [rad/s] Angular rate, body X.
 * @param angular_rate_radps_y [rad/s] Angular rate, body Y.
 * @param angular_rate_radps_z [rad/s] Angular rate, body Z.
 * @param specific_force_saturation_axes  Saturated axes.
 * @param angular_rate_saturation_axes  Saturated axes.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_inertial_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t boot_id,uint64_t time_us,uint8_t sensor_id,uint8_t valid_fields,float specific_force_body_mps2_x,float specific_force_body_mps2_y,float specific_force_body_mps2_z,float angular_rate_radps_x,float angular_rate_radps_y,float angular_rate_radps_z,uint8_t specific_force_saturation_axes,uint8_t angular_rate_saturation_axes)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_INERTIAL_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, specific_force_body_mps2_x);
    _mav_put_float(buf, 16, specific_force_body_mps2_y);
    _mav_put_float(buf, 20, specific_force_body_mps2_z);
    _mav_put_float(buf, 24, angular_rate_radps_x);
    _mav_put_float(buf, 28, angular_rate_radps_y);
    _mav_put_float(buf, 32, angular_rate_radps_z);
    _mav_put_uint8_t(buf, 36, sensor_id);
    _mav_put_uint8_t(buf, 37, valid_fields);
    _mav_put_uint8_t(buf, 38, specific_force_saturation_axes);
    _mav_put_uint8_t(buf, 39, angular_rate_saturation_axes);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_INERTIAL_LEN);
#else
    mavlink_hpt_inertial_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.specific_force_body_mps2_x = specific_force_body_mps2_x;
    packet.specific_force_body_mps2_y = specific_force_body_mps2_y;
    packet.specific_force_body_mps2_z = specific_force_body_mps2_z;
    packet.angular_rate_radps_x = angular_rate_radps_x;
    packet.angular_rate_radps_y = angular_rate_radps_y;
    packet.angular_rate_radps_z = angular_rate_radps_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.specific_force_saturation_axes = specific_force_saturation_axes;
    packet.angular_rate_saturation_axes = angular_rate_saturation_axes;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_INERTIAL_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_INERTIAL;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_HPT_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_CRC);
}

/**
 * @brief Encode a hpt_inertial struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param hpt_inertial C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_inertial_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_hpt_inertial_t* hpt_inertial)
{
    return mavlink_msg_hpt_inertial_pack(system_id, component_id, msg, hpt_inertial->boot_id, hpt_inertial->time_us, hpt_inertial->sensor_id, hpt_inertial->valid_fields, hpt_inertial->specific_force_body_mps2_x, hpt_inertial->specific_force_body_mps2_y, hpt_inertial->specific_force_body_mps2_z, hpt_inertial->angular_rate_radps_x, hpt_inertial->angular_rate_radps_y, hpt_inertial->angular_rate_radps_z, hpt_inertial->specific_force_saturation_axes, hpt_inertial->angular_rate_saturation_axes);
}

/**
 * @brief Encode a hpt_inertial struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param hpt_inertial C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_inertial_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_hpt_inertial_t* hpt_inertial)
{
    return mavlink_msg_hpt_inertial_pack_chan(system_id, component_id, chan, msg, hpt_inertial->boot_id, hpt_inertial->time_us, hpt_inertial->sensor_id, hpt_inertial->valid_fields, hpt_inertial->specific_force_body_mps2_x, hpt_inertial->specific_force_body_mps2_y, hpt_inertial->specific_force_body_mps2_z, hpt_inertial->angular_rate_radps_x, hpt_inertial->angular_rate_radps_y, hpt_inertial->angular_rate_radps_z, hpt_inertial->specific_force_saturation_axes, hpt_inertial->angular_rate_saturation_axes);
}

/**
 * @brief Encode a hpt_inertial struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param hpt_inertial C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_inertial_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_hpt_inertial_t* hpt_inertial)
{
    return mavlink_msg_hpt_inertial_pack_status(system_id, component_id, _status, msg,  hpt_inertial->boot_id, hpt_inertial->time_us, hpt_inertial->sensor_id, hpt_inertial->valid_fields, hpt_inertial->specific_force_body_mps2_x, hpt_inertial->specific_force_body_mps2_y, hpt_inertial->specific_force_body_mps2_z, hpt_inertial->angular_rate_radps_x, hpt_inertial->angular_rate_radps_y, hpt_inertial->angular_rate_radps_z, hpt_inertial->specific_force_saturation_axes, hpt_inertial->angular_rate_saturation_axes);
}

/**
 * @brief Send a hpt_inertial message
 * @param chan MAVLink channel to send the message
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Original collection-cycle time, microseconds since boot.
 * @param sensor_id  Physical sensor that produced the sample.
 * @param valid_fields  InertialMeasurement::ValidField bits.
 * @param specific_force_body_mps2_x [m/s/s] Specific force, body X.
 * @param specific_force_body_mps2_y [m/s/s] Specific force, body Y.
 * @param specific_force_body_mps2_z [m/s/s] Specific force, body Z.
 * @param angular_rate_radps_x [rad/s] Angular rate, body X.
 * @param angular_rate_radps_y [rad/s] Angular rate, body Y.
 * @param angular_rate_radps_z [rad/s] Angular rate, body Z.
 * @param specific_force_saturation_axes  Saturated axes.
 * @param angular_rate_saturation_axes  Saturated axes.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_hpt_inertial_send(mavlink_channel_t chan, uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float specific_force_body_mps2_x, float specific_force_body_mps2_y, float specific_force_body_mps2_z, float angular_rate_radps_x, float angular_rate_radps_y, float angular_rate_radps_z, uint8_t specific_force_saturation_axes, uint8_t angular_rate_saturation_axes)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_INERTIAL_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, specific_force_body_mps2_x);
    _mav_put_float(buf, 16, specific_force_body_mps2_y);
    _mav_put_float(buf, 20, specific_force_body_mps2_z);
    _mav_put_float(buf, 24, angular_rate_radps_x);
    _mav_put_float(buf, 28, angular_rate_radps_y);
    _mav_put_float(buf, 32, angular_rate_radps_z);
    _mav_put_uint8_t(buf, 36, sensor_id);
    _mav_put_uint8_t(buf, 37, valid_fields);
    _mav_put_uint8_t(buf, 38, specific_force_saturation_axes);
    _mav_put_uint8_t(buf, 39, angular_rate_saturation_axes);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_INERTIAL, buf, MAVLINK_MSG_ID_HPT_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_CRC);
#else
    mavlink_hpt_inertial_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.specific_force_body_mps2_x = specific_force_body_mps2_x;
    packet.specific_force_body_mps2_y = specific_force_body_mps2_y;
    packet.specific_force_body_mps2_z = specific_force_body_mps2_z;
    packet.angular_rate_radps_x = angular_rate_radps_x;
    packet.angular_rate_radps_y = angular_rate_radps_y;
    packet.angular_rate_radps_z = angular_rate_radps_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.specific_force_saturation_axes = specific_force_saturation_axes;
    packet.angular_rate_saturation_axes = angular_rate_saturation_axes;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_INERTIAL, (const char *)&packet, MAVLINK_MSG_ID_HPT_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_CRC);
#endif
}

/**
 * @brief Send a hpt_inertial message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_hpt_inertial_send_struct(mavlink_channel_t chan, const mavlink_hpt_inertial_t* hpt_inertial)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_hpt_inertial_send(chan, hpt_inertial->boot_id, hpt_inertial->time_us, hpt_inertial->sensor_id, hpt_inertial->valid_fields, hpt_inertial->specific_force_body_mps2_x, hpt_inertial->specific_force_body_mps2_y, hpt_inertial->specific_force_body_mps2_z, hpt_inertial->angular_rate_radps_x, hpt_inertial->angular_rate_radps_y, hpt_inertial->angular_rate_radps_z, hpt_inertial->specific_force_saturation_axes, hpt_inertial->angular_rate_saturation_axes);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_INERTIAL, (const char *)hpt_inertial, MAVLINK_MSG_ID_HPT_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_CRC);
#endif
}

#if MAVLINK_MSG_ID_HPT_INERTIAL_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_hpt_inertial_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float specific_force_body_mps2_x, float specific_force_body_mps2_y, float specific_force_body_mps2_z, float angular_rate_radps_x, float angular_rate_radps_y, float angular_rate_radps_z, uint8_t specific_force_saturation_axes, uint8_t angular_rate_saturation_axes)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, specific_force_body_mps2_x);
    _mav_put_float(buf, 16, specific_force_body_mps2_y);
    _mav_put_float(buf, 20, specific_force_body_mps2_z);
    _mav_put_float(buf, 24, angular_rate_radps_x);
    _mav_put_float(buf, 28, angular_rate_radps_y);
    _mav_put_float(buf, 32, angular_rate_radps_z);
    _mav_put_uint8_t(buf, 36, sensor_id);
    _mav_put_uint8_t(buf, 37, valid_fields);
    _mav_put_uint8_t(buf, 38, specific_force_saturation_axes);
    _mav_put_uint8_t(buf, 39, angular_rate_saturation_axes);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_INERTIAL, buf, MAVLINK_MSG_ID_HPT_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_CRC);
#else
    mavlink_hpt_inertial_t *packet = (mavlink_hpt_inertial_t *)msgbuf;
    packet->time_us = time_us;
    packet->boot_id = boot_id;
    packet->specific_force_body_mps2_x = specific_force_body_mps2_x;
    packet->specific_force_body_mps2_y = specific_force_body_mps2_y;
    packet->specific_force_body_mps2_z = specific_force_body_mps2_z;
    packet->angular_rate_radps_x = angular_rate_radps_x;
    packet->angular_rate_radps_y = angular_rate_radps_y;
    packet->angular_rate_radps_z = angular_rate_radps_z;
    packet->sensor_id = sensor_id;
    packet->valid_fields = valid_fields;
    packet->specific_force_saturation_axes = specific_force_saturation_axes;
    packet->angular_rate_saturation_axes = angular_rate_saturation_axes;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_INERTIAL, (const char *)packet, MAVLINK_MSG_ID_HPT_INERTIAL_MIN_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_LEN, MAVLINK_MSG_ID_HPT_INERTIAL_CRC);
#endif
}
#endif

#endif

// MESSAGE HPT_INERTIAL UNPACKING


/**
 * @brief Get field boot_id from hpt_inertial message
 *
 * @return  Changes on every flight-computer boot.
 */
static inline uint32_t mavlink_msg_hpt_inertial_get_boot_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  8);
}

/**
 * @brief Get field time_us from hpt_inertial message
 *
 * @return [us] Original collection-cycle time, microseconds since boot.
 */
static inline uint64_t mavlink_msg_hpt_inertial_get_time_us(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  0);
}

/**
 * @brief Get field sensor_id from hpt_inertial message
 *
 * @return  Physical sensor that produced the sample.
 */
static inline uint8_t mavlink_msg_hpt_inertial_get_sensor_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  36);
}

/**
 * @brief Get field valid_fields from hpt_inertial message
 *
 * @return  InertialMeasurement::ValidField bits.
 */
static inline uint8_t mavlink_msg_hpt_inertial_get_valid_fields(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  37);
}

/**
 * @brief Get field specific_force_body_mps2_x from hpt_inertial message
 *
 * @return [m/s/s] Specific force, body X.
 */
static inline float mavlink_msg_hpt_inertial_get_specific_force_body_mps2_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field specific_force_body_mps2_y from hpt_inertial message
 *
 * @return [m/s/s] Specific force, body Y.
 */
static inline float mavlink_msg_hpt_inertial_get_specific_force_body_mps2_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field specific_force_body_mps2_z from hpt_inertial message
 *
 * @return [m/s/s] Specific force, body Z.
 */
static inline float mavlink_msg_hpt_inertial_get_specific_force_body_mps2_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Get field angular_rate_radps_x from hpt_inertial message
 *
 * @return [rad/s] Angular rate, body X.
 */
static inline float mavlink_msg_hpt_inertial_get_angular_rate_radps_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  24);
}

/**
 * @brief Get field angular_rate_radps_y from hpt_inertial message
 *
 * @return [rad/s] Angular rate, body Y.
 */
static inline float mavlink_msg_hpt_inertial_get_angular_rate_radps_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  28);
}

/**
 * @brief Get field angular_rate_radps_z from hpt_inertial message
 *
 * @return [rad/s] Angular rate, body Z.
 */
static inline float mavlink_msg_hpt_inertial_get_angular_rate_radps_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  32);
}

/**
 * @brief Get field specific_force_saturation_axes from hpt_inertial message
 *
 * @return  Saturated axes.
 */
static inline uint8_t mavlink_msg_hpt_inertial_get_specific_force_saturation_axes(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  38);
}

/**
 * @brief Get field angular_rate_saturation_axes from hpt_inertial message
 *
 * @return  Saturated axes.
 */
static inline uint8_t mavlink_msg_hpt_inertial_get_angular_rate_saturation_axes(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  39);
}

/**
 * @brief Decode a hpt_inertial message into a struct
 *
 * @param msg The message to decode
 * @param hpt_inertial C-struct to decode the message contents into
 */
static inline void mavlink_msg_hpt_inertial_decode(const mavlink_message_t* msg, mavlink_hpt_inertial_t* hpt_inertial)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    hpt_inertial->time_us = mavlink_msg_hpt_inertial_get_time_us(msg);
    hpt_inertial->boot_id = mavlink_msg_hpt_inertial_get_boot_id(msg);
    hpt_inertial->specific_force_body_mps2_x = mavlink_msg_hpt_inertial_get_specific_force_body_mps2_x(msg);
    hpt_inertial->specific_force_body_mps2_y = mavlink_msg_hpt_inertial_get_specific_force_body_mps2_y(msg);
    hpt_inertial->specific_force_body_mps2_z = mavlink_msg_hpt_inertial_get_specific_force_body_mps2_z(msg);
    hpt_inertial->angular_rate_radps_x = mavlink_msg_hpt_inertial_get_angular_rate_radps_x(msg);
    hpt_inertial->angular_rate_radps_y = mavlink_msg_hpt_inertial_get_angular_rate_radps_y(msg);
    hpt_inertial->angular_rate_radps_z = mavlink_msg_hpt_inertial_get_angular_rate_radps_z(msg);
    hpt_inertial->sensor_id = mavlink_msg_hpt_inertial_get_sensor_id(msg);
    hpt_inertial->valid_fields = mavlink_msg_hpt_inertial_get_valid_fields(msg);
    hpt_inertial->specific_force_saturation_axes = mavlink_msg_hpt_inertial_get_specific_force_saturation_axes(msg);
    hpt_inertial->angular_rate_saturation_axes = mavlink_msg_hpt_inertial_get_angular_rate_saturation_axes(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_HPT_INERTIAL_LEN? msg->len : MAVLINK_MSG_ID_HPT_INERTIAL_LEN;
        memset(hpt_inertial, 0, MAVLINK_MSG_ID_HPT_INERTIAL_LEN);
    memcpy(hpt_inertial, _MAV_PAYLOAD(msg), len);
#endif
}
