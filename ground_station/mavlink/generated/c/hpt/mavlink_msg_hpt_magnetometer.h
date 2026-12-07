#pragma once
// MESSAGE HPT_MAGNETOMETER PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_HPT_MAGNETOMETER 62005


typedef struct __mavlink_hpt_magnetometer_t {
 uint64_t time_us; /*< [us] Acquisition time, microseconds since boot.*/
 uint32_t boot_id; /*<  Changes on every flight-computer boot.*/
 float magnetic_field_body_ut_x; /*<  Magnetic field, body X, microtesla.*/
 float magnetic_field_body_ut_y; /*<  Magnetic field, body Y, microtesla.*/
 float magnetic_field_body_ut_z; /*<  Magnetic field, body Z, microtesla.*/
 uint8_t sensor_id; /*<  Physical sensor.*/
 uint8_t valid_fields; /*<  MagnetometerSample::ValidField bits.*/
 uint8_t saturation_axes; /*<  Saturated axes.*/
} mavlink_hpt_magnetometer_t;

#define MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN 27
#define MAVLINK_MSG_ID_HPT_MAGNETOMETER_MIN_LEN 27
#define MAVLINK_MSG_ID_62005_LEN 27
#define MAVLINK_MSG_ID_62005_MIN_LEN 27

#define MAVLINK_MSG_ID_HPT_MAGNETOMETER_CRC 181
#define MAVLINK_MSG_ID_62005_CRC 181



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_HPT_MAGNETOMETER { \
    62005, \
    "HPT_MAGNETOMETER", \
    8, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_magnetometer_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_magnetometer_t, time_us) }, \
         { "sensor_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 24, offsetof(mavlink_hpt_magnetometer_t, sensor_id) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 25, offsetof(mavlink_hpt_magnetometer_t, valid_fields) }, \
         { "magnetic_field_body_ut_x", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_hpt_magnetometer_t, magnetic_field_body_ut_x) }, \
         { "magnetic_field_body_ut_y", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_hpt_magnetometer_t, magnetic_field_body_ut_y) }, \
         { "magnetic_field_body_ut_z", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_hpt_magnetometer_t, magnetic_field_body_ut_z) }, \
         { "saturation_axes", NULL, MAVLINK_TYPE_UINT8_T, 0, 26, offsetof(mavlink_hpt_magnetometer_t, saturation_axes) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_HPT_MAGNETOMETER { \
    "HPT_MAGNETOMETER", \
    8, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_magnetometer_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_magnetometer_t, time_us) }, \
         { "sensor_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 24, offsetof(mavlink_hpt_magnetometer_t, sensor_id) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 25, offsetof(mavlink_hpt_magnetometer_t, valid_fields) }, \
         { "magnetic_field_body_ut_x", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_hpt_magnetometer_t, magnetic_field_body_ut_x) }, \
         { "magnetic_field_body_ut_y", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_hpt_magnetometer_t, magnetic_field_body_ut_y) }, \
         { "magnetic_field_body_ut_z", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_hpt_magnetometer_t, magnetic_field_body_ut_z) }, \
         { "saturation_axes", NULL, MAVLINK_TYPE_UINT8_T, 0, 26, offsetof(mavlink_hpt_magnetometer_t, saturation_axes) }, \
         } \
}
#endif

/**
 * @brief Pack a hpt_magnetometer message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Acquisition time, microseconds since boot.
 * @param sensor_id  Physical sensor.
 * @param valid_fields  MagnetometerSample::ValidField bits.
 * @param magnetic_field_body_ut_x  Magnetic field, body X, microtesla.
 * @param magnetic_field_body_ut_y  Magnetic field, body Y, microtesla.
 * @param magnetic_field_body_ut_z  Magnetic field, body Z, microtesla.
 * @param saturation_axes  Saturated axes.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_magnetometer_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float magnetic_field_body_ut_x, float magnetic_field_body_ut_y, float magnetic_field_body_ut_z, uint8_t saturation_axes)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, magnetic_field_body_ut_x);
    _mav_put_float(buf, 16, magnetic_field_body_ut_y);
    _mav_put_float(buf, 20, magnetic_field_body_ut_z);
    _mav_put_uint8_t(buf, 24, sensor_id);
    _mav_put_uint8_t(buf, 25, valid_fields);
    _mav_put_uint8_t(buf, 26, saturation_axes);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN);
#else
    mavlink_hpt_magnetometer_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.magnetic_field_body_ut_x = magnetic_field_body_ut_x;
    packet.magnetic_field_body_ut_y = magnetic_field_body_ut_y;
    packet.magnetic_field_body_ut_z = magnetic_field_body_ut_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.saturation_axes = saturation_axes;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_MAGNETOMETER;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_HPT_MAGNETOMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_CRC);
}

/**
 * @brief Pack a hpt_magnetometer message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Acquisition time, microseconds since boot.
 * @param sensor_id  Physical sensor.
 * @param valid_fields  MagnetometerSample::ValidField bits.
 * @param magnetic_field_body_ut_x  Magnetic field, body X, microtesla.
 * @param magnetic_field_body_ut_y  Magnetic field, body Y, microtesla.
 * @param magnetic_field_body_ut_z  Magnetic field, body Z, microtesla.
 * @param saturation_axes  Saturated axes.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_magnetometer_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float magnetic_field_body_ut_x, float magnetic_field_body_ut_y, float magnetic_field_body_ut_z, uint8_t saturation_axes)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, magnetic_field_body_ut_x);
    _mav_put_float(buf, 16, magnetic_field_body_ut_y);
    _mav_put_float(buf, 20, magnetic_field_body_ut_z);
    _mav_put_uint8_t(buf, 24, sensor_id);
    _mav_put_uint8_t(buf, 25, valid_fields);
    _mav_put_uint8_t(buf, 26, saturation_axes);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN);
#else
    mavlink_hpt_magnetometer_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.magnetic_field_body_ut_x = magnetic_field_body_ut_x;
    packet.magnetic_field_body_ut_y = magnetic_field_body_ut_y;
    packet.magnetic_field_body_ut_z = magnetic_field_body_ut_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.saturation_axes = saturation_axes;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_MAGNETOMETER;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_MAGNETOMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_MAGNETOMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN);
#endif
}

/**
 * @brief Pack a hpt_magnetometer message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Acquisition time, microseconds since boot.
 * @param sensor_id  Physical sensor.
 * @param valid_fields  MagnetometerSample::ValidField bits.
 * @param magnetic_field_body_ut_x  Magnetic field, body X, microtesla.
 * @param magnetic_field_body_ut_y  Magnetic field, body Y, microtesla.
 * @param magnetic_field_body_ut_z  Magnetic field, body Z, microtesla.
 * @param saturation_axes  Saturated axes.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_magnetometer_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t boot_id,uint64_t time_us,uint8_t sensor_id,uint8_t valid_fields,float magnetic_field_body_ut_x,float magnetic_field_body_ut_y,float magnetic_field_body_ut_z,uint8_t saturation_axes)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, magnetic_field_body_ut_x);
    _mav_put_float(buf, 16, magnetic_field_body_ut_y);
    _mav_put_float(buf, 20, magnetic_field_body_ut_z);
    _mav_put_uint8_t(buf, 24, sensor_id);
    _mav_put_uint8_t(buf, 25, valid_fields);
    _mav_put_uint8_t(buf, 26, saturation_axes);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN);
#else
    mavlink_hpt_magnetometer_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.magnetic_field_body_ut_x = magnetic_field_body_ut_x;
    packet.magnetic_field_body_ut_y = magnetic_field_body_ut_y;
    packet.magnetic_field_body_ut_z = magnetic_field_body_ut_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.saturation_axes = saturation_axes;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_MAGNETOMETER;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_HPT_MAGNETOMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_CRC);
}

/**
 * @brief Encode a hpt_magnetometer struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param hpt_magnetometer C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_magnetometer_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_hpt_magnetometer_t* hpt_magnetometer)
{
    return mavlink_msg_hpt_magnetometer_pack(system_id, component_id, msg, hpt_magnetometer->boot_id, hpt_magnetometer->time_us, hpt_magnetometer->sensor_id, hpt_magnetometer->valid_fields, hpt_magnetometer->magnetic_field_body_ut_x, hpt_magnetometer->magnetic_field_body_ut_y, hpt_magnetometer->magnetic_field_body_ut_z, hpt_magnetometer->saturation_axes);
}

/**
 * @brief Encode a hpt_magnetometer struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param hpt_magnetometer C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_magnetometer_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_hpt_magnetometer_t* hpt_magnetometer)
{
    return mavlink_msg_hpt_magnetometer_pack_chan(system_id, component_id, chan, msg, hpt_magnetometer->boot_id, hpt_magnetometer->time_us, hpt_magnetometer->sensor_id, hpt_magnetometer->valid_fields, hpt_magnetometer->magnetic_field_body_ut_x, hpt_magnetometer->magnetic_field_body_ut_y, hpt_magnetometer->magnetic_field_body_ut_z, hpt_magnetometer->saturation_axes);
}

/**
 * @brief Encode a hpt_magnetometer struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param hpt_magnetometer C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_magnetometer_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_hpt_magnetometer_t* hpt_magnetometer)
{
    return mavlink_msg_hpt_magnetometer_pack_status(system_id, component_id, _status, msg,  hpt_magnetometer->boot_id, hpt_magnetometer->time_us, hpt_magnetometer->sensor_id, hpt_magnetometer->valid_fields, hpt_magnetometer->magnetic_field_body_ut_x, hpt_magnetometer->magnetic_field_body_ut_y, hpt_magnetometer->magnetic_field_body_ut_z, hpt_magnetometer->saturation_axes);
}

/**
 * @brief Send a hpt_magnetometer message
 * @param chan MAVLink channel to send the message
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Acquisition time, microseconds since boot.
 * @param sensor_id  Physical sensor.
 * @param valid_fields  MagnetometerSample::ValidField bits.
 * @param magnetic_field_body_ut_x  Magnetic field, body X, microtesla.
 * @param magnetic_field_body_ut_y  Magnetic field, body Y, microtesla.
 * @param magnetic_field_body_ut_z  Magnetic field, body Z, microtesla.
 * @param saturation_axes  Saturated axes.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_hpt_magnetometer_send(mavlink_channel_t chan, uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float magnetic_field_body_ut_x, float magnetic_field_body_ut_y, float magnetic_field_body_ut_z, uint8_t saturation_axes)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, magnetic_field_body_ut_x);
    _mav_put_float(buf, 16, magnetic_field_body_ut_y);
    _mav_put_float(buf, 20, magnetic_field_body_ut_z);
    _mav_put_uint8_t(buf, 24, sensor_id);
    _mav_put_uint8_t(buf, 25, valid_fields);
    _mav_put_uint8_t(buf, 26, saturation_axes);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_MAGNETOMETER, buf, MAVLINK_MSG_ID_HPT_MAGNETOMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_CRC);
#else
    mavlink_hpt_magnetometer_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.magnetic_field_body_ut_x = magnetic_field_body_ut_x;
    packet.magnetic_field_body_ut_y = magnetic_field_body_ut_y;
    packet.magnetic_field_body_ut_z = magnetic_field_body_ut_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.saturation_axes = saturation_axes;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_MAGNETOMETER, (const char *)&packet, MAVLINK_MSG_ID_HPT_MAGNETOMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_CRC);
#endif
}

/**
 * @brief Send a hpt_magnetometer message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_hpt_magnetometer_send_struct(mavlink_channel_t chan, const mavlink_hpt_magnetometer_t* hpt_magnetometer)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_hpt_magnetometer_send(chan, hpt_magnetometer->boot_id, hpt_magnetometer->time_us, hpt_magnetometer->sensor_id, hpt_magnetometer->valid_fields, hpt_magnetometer->magnetic_field_body_ut_x, hpt_magnetometer->magnetic_field_body_ut_y, hpt_magnetometer->magnetic_field_body_ut_z, hpt_magnetometer->saturation_axes);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_MAGNETOMETER, (const char *)hpt_magnetometer, MAVLINK_MSG_ID_HPT_MAGNETOMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_CRC);
#endif
}

#if MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_hpt_magnetometer_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float magnetic_field_body_ut_x, float magnetic_field_body_ut_y, float magnetic_field_body_ut_z, uint8_t saturation_axes)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, magnetic_field_body_ut_x);
    _mav_put_float(buf, 16, magnetic_field_body_ut_y);
    _mav_put_float(buf, 20, magnetic_field_body_ut_z);
    _mav_put_uint8_t(buf, 24, sensor_id);
    _mav_put_uint8_t(buf, 25, valid_fields);
    _mav_put_uint8_t(buf, 26, saturation_axes);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_MAGNETOMETER, buf, MAVLINK_MSG_ID_HPT_MAGNETOMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_CRC);
#else
    mavlink_hpt_magnetometer_t *packet = (mavlink_hpt_magnetometer_t *)msgbuf;
    packet->time_us = time_us;
    packet->boot_id = boot_id;
    packet->magnetic_field_body_ut_x = magnetic_field_body_ut_x;
    packet->magnetic_field_body_ut_y = magnetic_field_body_ut_y;
    packet->magnetic_field_body_ut_z = magnetic_field_body_ut_z;
    packet->sensor_id = sensor_id;
    packet->valid_fields = valid_fields;
    packet->saturation_axes = saturation_axes;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_MAGNETOMETER, (const char *)packet, MAVLINK_MSG_ID_HPT_MAGNETOMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN, MAVLINK_MSG_ID_HPT_MAGNETOMETER_CRC);
#endif
}
#endif

#endif

// MESSAGE HPT_MAGNETOMETER UNPACKING


/**
 * @brief Get field boot_id from hpt_magnetometer message
 *
 * @return  Changes on every flight-computer boot.
 */
static inline uint32_t mavlink_msg_hpt_magnetometer_get_boot_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  8);
}

/**
 * @brief Get field time_us from hpt_magnetometer message
 *
 * @return [us] Acquisition time, microseconds since boot.
 */
static inline uint64_t mavlink_msg_hpt_magnetometer_get_time_us(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  0);
}

/**
 * @brief Get field sensor_id from hpt_magnetometer message
 *
 * @return  Physical sensor.
 */
static inline uint8_t mavlink_msg_hpt_magnetometer_get_sensor_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  24);
}

/**
 * @brief Get field valid_fields from hpt_magnetometer message
 *
 * @return  MagnetometerSample::ValidField bits.
 */
static inline uint8_t mavlink_msg_hpt_magnetometer_get_valid_fields(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  25);
}

/**
 * @brief Get field magnetic_field_body_ut_x from hpt_magnetometer message
 *
 * @return  Magnetic field, body X, microtesla.
 */
static inline float mavlink_msg_hpt_magnetometer_get_magnetic_field_body_ut_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field magnetic_field_body_ut_y from hpt_magnetometer message
 *
 * @return  Magnetic field, body Y, microtesla.
 */
static inline float mavlink_msg_hpt_magnetometer_get_magnetic_field_body_ut_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field magnetic_field_body_ut_z from hpt_magnetometer message
 *
 * @return  Magnetic field, body Z, microtesla.
 */
static inline float mavlink_msg_hpt_magnetometer_get_magnetic_field_body_ut_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Get field saturation_axes from hpt_magnetometer message
 *
 * @return  Saturated axes.
 */
static inline uint8_t mavlink_msg_hpt_magnetometer_get_saturation_axes(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  26);
}

/**
 * @brief Decode a hpt_magnetometer message into a struct
 *
 * @param msg The message to decode
 * @param hpt_magnetometer C-struct to decode the message contents into
 */
static inline void mavlink_msg_hpt_magnetometer_decode(const mavlink_message_t* msg, mavlink_hpt_magnetometer_t* hpt_magnetometer)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    hpt_magnetometer->time_us = mavlink_msg_hpt_magnetometer_get_time_us(msg);
    hpt_magnetometer->boot_id = mavlink_msg_hpt_magnetometer_get_boot_id(msg);
    hpt_magnetometer->magnetic_field_body_ut_x = mavlink_msg_hpt_magnetometer_get_magnetic_field_body_ut_x(msg);
    hpt_magnetometer->magnetic_field_body_ut_y = mavlink_msg_hpt_magnetometer_get_magnetic_field_body_ut_y(msg);
    hpt_magnetometer->magnetic_field_body_ut_z = mavlink_msg_hpt_magnetometer_get_magnetic_field_body_ut_z(msg);
    hpt_magnetometer->sensor_id = mavlink_msg_hpt_magnetometer_get_sensor_id(msg);
    hpt_magnetometer->valid_fields = mavlink_msg_hpt_magnetometer_get_valid_fields(msg);
    hpt_magnetometer->saturation_axes = mavlink_msg_hpt_magnetometer_get_saturation_axes(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN? msg->len : MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN;
        memset(hpt_magnetometer, 0, MAVLINK_MSG_ID_HPT_MAGNETOMETER_LEN);
    memcpy(hpt_magnetometer, _MAV_PAYLOAD(msg), len);
#endif
}
