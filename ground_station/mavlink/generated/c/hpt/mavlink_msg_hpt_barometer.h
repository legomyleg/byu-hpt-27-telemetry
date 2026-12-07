#pragma once
// MESSAGE HPT_BAROMETER PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_HPT_BAROMETER 62004


typedef struct __mavlink_hpt_barometer_t {
 uint64_t time_us; /*< [us] Acquisition time, microseconds since boot.*/
 uint32_t boot_id; /*<  Changes on every flight-computer boot.*/
 float pressure_pa; /*< [Pa] Static pressure.*/
 float temperature_c; /*< [degC] Sensor temperature.*/
 uint8_t sensor_id; /*<  Physical sensor.*/
 uint8_t valid_fields; /*<  BarometerSample::ValidField bits.*/
} mavlink_hpt_barometer_t;

#define MAVLINK_MSG_ID_HPT_BAROMETER_LEN 22
#define MAVLINK_MSG_ID_HPT_BAROMETER_MIN_LEN 22
#define MAVLINK_MSG_ID_62004_LEN 22
#define MAVLINK_MSG_ID_62004_MIN_LEN 22

#define MAVLINK_MSG_ID_HPT_BAROMETER_CRC 75
#define MAVLINK_MSG_ID_62004_CRC 75



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_HPT_BAROMETER { \
    62004, \
    "HPT_BAROMETER", \
    6, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_barometer_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_barometer_t, time_us) }, \
         { "sensor_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 20, offsetof(mavlink_hpt_barometer_t, sensor_id) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 21, offsetof(mavlink_hpt_barometer_t, valid_fields) }, \
         { "pressure_pa", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_hpt_barometer_t, pressure_pa) }, \
         { "temperature_c", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_hpt_barometer_t, temperature_c) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_HPT_BAROMETER { \
    "HPT_BAROMETER", \
    6, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_barometer_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_barometer_t, time_us) }, \
         { "sensor_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 20, offsetof(mavlink_hpt_barometer_t, sensor_id) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 21, offsetof(mavlink_hpt_barometer_t, valid_fields) }, \
         { "pressure_pa", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_hpt_barometer_t, pressure_pa) }, \
         { "temperature_c", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_hpt_barometer_t, temperature_c) }, \
         } \
}
#endif

/**
 * @brief Pack a hpt_barometer message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Acquisition time, microseconds since boot.
 * @param sensor_id  Physical sensor.
 * @param valid_fields  BarometerSample::ValidField bits.
 * @param pressure_pa [Pa] Static pressure.
 * @param temperature_c [degC] Sensor temperature.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_barometer_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float pressure_pa, float temperature_c)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_BAROMETER_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, pressure_pa);
    _mav_put_float(buf, 16, temperature_c);
    _mav_put_uint8_t(buf, 20, sensor_id);
    _mav_put_uint8_t(buf, 21, valid_fields);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_BAROMETER_LEN);
#else
    mavlink_hpt_barometer_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.pressure_pa = pressure_pa;
    packet.temperature_c = temperature_c;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_BAROMETER_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_BAROMETER;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_HPT_BAROMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_CRC);
}

/**
 * @brief Pack a hpt_barometer message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Acquisition time, microseconds since boot.
 * @param sensor_id  Physical sensor.
 * @param valid_fields  BarometerSample::ValidField bits.
 * @param pressure_pa [Pa] Static pressure.
 * @param temperature_c [degC] Sensor temperature.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_barometer_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float pressure_pa, float temperature_c)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_BAROMETER_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, pressure_pa);
    _mav_put_float(buf, 16, temperature_c);
    _mav_put_uint8_t(buf, 20, sensor_id);
    _mav_put_uint8_t(buf, 21, valid_fields);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_BAROMETER_LEN);
#else
    mavlink_hpt_barometer_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.pressure_pa = pressure_pa;
    packet.temperature_c = temperature_c;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_BAROMETER_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_BAROMETER;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_BAROMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_BAROMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_LEN);
#endif
}

/**
 * @brief Pack a hpt_barometer message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Acquisition time, microseconds since boot.
 * @param sensor_id  Physical sensor.
 * @param valid_fields  BarometerSample::ValidField bits.
 * @param pressure_pa [Pa] Static pressure.
 * @param temperature_c [degC] Sensor temperature.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_barometer_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t boot_id,uint64_t time_us,uint8_t sensor_id,uint8_t valid_fields,float pressure_pa,float temperature_c)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_BAROMETER_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, pressure_pa);
    _mav_put_float(buf, 16, temperature_c);
    _mav_put_uint8_t(buf, 20, sensor_id);
    _mav_put_uint8_t(buf, 21, valid_fields);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_BAROMETER_LEN);
#else
    mavlink_hpt_barometer_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.pressure_pa = pressure_pa;
    packet.temperature_c = temperature_c;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_BAROMETER_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_BAROMETER;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_HPT_BAROMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_CRC);
}

/**
 * @brief Encode a hpt_barometer struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param hpt_barometer C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_barometer_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_hpt_barometer_t* hpt_barometer)
{
    return mavlink_msg_hpt_barometer_pack(system_id, component_id, msg, hpt_barometer->boot_id, hpt_barometer->time_us, hpt_barometer->sensor_id, hpt_barometer->valid_fields, hpt_barometer->pressure_pa, hpt_barometer->temperature_c);
}

/**
 * @brief Encode a hpt_barometer struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param hpt_barometer C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_barometer_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_hpt_barometer_t* hpt_barometer)
{
    return mavlink_msg_hpt_barometer_pack_chan(system_id, component_id, chan, msg, hpt_barometer->boot_id, hpt_barometer->time_us, hpt_barometer->sensor_id, hpt_barometer->valid_fields, hpt_barometer->pressure_pa, hpt_barometer->temperature_c);
}

/**
 * @brief Encode a hpt_barometer struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param hpt_barometer C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_barometer_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_hpt_barometer_t* hpt_barometer)
{
    return mavlink_msg_hpt_barometer_pack_status(system_id, component_id, _status, msg,  hpt_barometer->boot_id, hpt_barometer->time_us, hpt_barometer->sensor_id, hpt_barometer->valid_fields, hpt_barometer->pressure_pa, hpt_barometer->temperature_c);
}

/**
 * @brief Send a hpt_barometer message
 * @param chan MAVLink channel to send the message
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Acquisition time, microseconds since boot.
 * @param sensor_id  Physical sensor.
 * @param valid_fields  BarometerSample::ValidField bits.
 * @param pressure_pa [Pa] Static pressure.
 * @param temperature_c [degC] Sensor temperature.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_hpt_barometer_send(mavlink_channel_t chan, uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float pressure_pa, float temperature_c)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_BAROMETER_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, pressure_pa);
    _mav_put_float(buf, 16, temperature_c);
    _mav_put_uint8_t(buf, 20, sensor_id);
    _mav_put_uint8_t(buf, 21, valid_fields);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_BAROMETER, buf, MAVLINK_MSG_ID_HPT_BAROMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_CRC);
#else
    mavlink_hpt_barometer_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.pressure_pa = pressure_pa;
    packet.temperature_c = temperature_c;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_BAROMETER, (const char *)&packet, MAVLINK_MSG_ID_HPT_BAROMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_CRC);
#endif
}

/**
 * @brief Send a hpt_barometer message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_hpt_barometer_send_struct(mavlink_channel_t chan, const mavlink_hpt_barometer_t* hpt_barometer)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_hpt_barometer_send(chan, hpt_barometer->boot_id, hpt_barometer->time_us, hpt_barometer->sensor_id, hpt_barometer->valid_fields, hpt_barometer->pressure_pa, hpt_barometer->temperature_c);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_BAROMETER, (const char *)hpt_barometer, MAVLINK_MSG_ID_HPT_BAROMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_CRC);
#endif
}

#if MAVLINK_MSG_ID_HPT_BAROMETER_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_hpt_barometer_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, float pressure_pa, float temperature_c)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, pressure_pa);
    _mav_put_float(buf, 16, temperature_c);
    _mav_put_uint8_t(buf, 20, sensor_id);
    _mav_put_uint8_t(buf, 21, valid_fields);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_BAROMETER, buf, MAVLINK_MSG_ID_HPT_BAROMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_CRC);
#else
    mavlink_hpt_barometer_t *packet = (mavlink_hpt_barometer_t *)msgbuf;
    packet->time_us = time_us;
    packet->boot_id = boot_id;
    packet->pressure_pa = pressure_pa;
    packet->temperature_c = temperature_c;
    packet->sensor_id = sensor_id;
    packet->valid_fields = valid_fields;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_BAROMETER, (const char *)packet, MAVLINK_MSG_ID_HPT_BAROMETER_MIN_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_LEN, MAVLINK_MSG_ID_HPT_BAROMETER_CRC);
#endif
}
#endif

#endif

// MESSAGE HPT_BAROMETER UNPACKING


/**
 * @brief Get field boot_id from hpt_barometer message
 *
 * @return  Changes on every flight-computer boot.
 */
static inline uint32_t mavlink_msg_hpt_barometer_get_boot_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  8);
}

/**
 * @brief Get field time_us from hpt_barometer message
 *
 * @return [us] Acquisition time, microseconds since boot.
 */
static inline uint64_t mavlink_msg_hpt_barometer_get_time_us(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  0);
}

/**
 * @brief Get field sensor_id from hpt_barometer message
 *
 * @return  Physical sensor.
 */
static inline uint8_t mavlink_msg_hpt_barometer_get_sensor_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  20);
}

/**
 * @brief Get field valid_fields from hpt_barometer message
 *
 * @return  BarometerSample::ValidField bits.
 */
static inline uint8_t mavlink_msg_hpt_barometer_get_valid_fields(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  21);
}

/**
 * @brief Get field pressure_pa from hpt_barometer message
 *
 * @return [Pa] Static pressure.
 */
static inline float mavlink_msg_hpt_barometer_get_pressure_pa(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field temperature_c from hpt_barometer message
 *
 * @return [degC] Sensor temperature.
 */
static inline float mavlink_msg_hpt_barometer_get_temperature_c(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Decode a hpt_barometer message into a struct
 *
 * @param msg The message to decode
 * @param hpt_barometer C-struct to decode the message contents into
 */
static inline void mavlink_msg_hpt_barometer_decode(const mavlink_message_t* msg, mavlink_hpt_barometer_t* hpt_barometer)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    hpt_barometer->time_us = mavlink_msg_hpt_barometer_get_time_us(msg);
    hpt_barometer->boot_id = mavlink_msg_hpt_barometer_get_boot_id(msg);
    hpt_barometer->pressure_pa = mavlink_msg_hpt_barometer_get_pressure_pa(msg);
    hpt_barometer->temperature_c = mavlink_msg_hpt_barometer_get_temperature_c(msg);
    hpt_barometer->sensor_id = mavlink_msg_hpt_barometer_get_sensor_id(msg);
    hpt_barometer->valid_fields = mavlink_msg_hpt_barometer_get_valid_fields(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_HPT_BAROMETER_LEN? msg->len : MAVLINK_MSG_ID_HPT_BAROMETER_LEN;
        memset(hpt_barometer, 0, MAVLINK_MSG_ID_HPT_BAROMETER_LEN);
    memcpy(hpt_barometer, _MAV_PAYLOAD(msg), len);
#endif
}
