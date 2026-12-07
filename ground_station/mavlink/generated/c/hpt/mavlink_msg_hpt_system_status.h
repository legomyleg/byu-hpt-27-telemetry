#pragma once
// MESSAGE HPT_SYSTEM_STATUS PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_HPT_SYSTEM_STATUS 62007


typedef struct __mavlink_hpt_system_status_t {
 uint64_t time_us; /*< [us] Snapshot time, microseconds since boot.*/
 uint32_t boot_id; /*<  Changes on every flight-computer boot.*/
 float battery_voltage_v; /*< [V] Battery voltage.*/
 float board_temperature_c; /*< [degC] Board temperature.*/
 uint32_t active_faults; /*<  Combined FaultFlag bits.*/
 uint8_t valid_fields; /*<  SystemStatus::ValidField bits.*/
 uint8_t flight_phase; /*<  Current flight phase.*/
 uint8_t logging_status; /*<  Onboard logging status.*/
} mavlink_hpt_system_status_t;

#define MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN 27
#define MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_MIN_LEN 27
#define MAVLINK_MSG_ID_62007_LEN 27
#define MAVLINK_MSG_ID_62007_MIN_LEN 27

#define MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_CRC 196
#define MAVLINK_MSG_ID_62007_CRC 196



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_HPT_SYSTEM_STATUS { \
    62007, \
    "HPT_SYSTEM_STATUS", \
    8, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_system_status_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_system_status_t, time_us) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 24, offsetof(mavlink_hpt_system_status_t, valid_fields) }, \
         { "flight_phase", NULL, MAVLINK_TYPE_UINT8_T, 0, 25, offsetof(mavlink_hpt_system_status_t, flight_phase) }, \
         { "logging_status", NULL, MAVLINK_TYPE_UINT8_T, 0, 26, offsetof(mavlink_hpt_system_status_t, logging_status) }, \
         { "battery_voltage_v", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_hpt_system_status_t, battery_voltage_v) }, \
         { "board_temperature_c", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_hpt_system_status_t, board_temperature_c) }, \
         { "active_faults", NULL, MAVLINK_TYPE_UINT32_T, 0, 20, offsetof(mavlink_hpt_system_status_t, active_faults) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_HPT_SYSTEM_STATUS { \
    "HPT_SYSTEM_STATUS", \
    8, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_system_status_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_system_status_t, time_us) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 24, offsetof(mavlink_hpt_system_status_t, valid_fields) }, \
         { "flight_phase", NULL, MAVLINK_TYPE_UINT8_T, 0, 25, offsetof(mavlink_hpt_system_status_t, flight_phase) }, \
         { "logging_status", NULL, MAVLINK_TYPE_UINT8_T, 0, 26, offsetof(mavlink_hpt_system_status_t, logging_status) }, \
         { "battery_voltage_v", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_hpt_system_status_t, battery_voltage_v) }, \
         { "board_temperature_c", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_hpt_system_status_t, board_temperature_c) }, \
         { "active_faults", NULL, MAVLINK_TYPE_UINT32_T, 0, 20, offsetof(mavlink_hpt_system_status_t, active_faults) }, \
         } \
}
#endif

/**
 * @brief Pack a hpt_system_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Snapshot time, microseconds since boot.
 * @param valid_fields  SystemStatus::ValidField bits.
 * @param flight_phase  Current flight phase.
 * @param logging_status  Onboard logging status.
 * @param battery_voltage_v [V] Battery voltage.
 * @param board_temperature_c [degC] Board temperature.
 * @param active_faults  Combined FaultFlag bits.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_system_status_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t valid_fields, uint8_t flight_phase, uint8_t logging_status, float battery_voltage_v, float board_temperature_c, uint32_t active_faults)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, battery_voltage_v);
    _mav_put_float(buf, 16, board_temperature_c);
    _mav_put_uint32_t(buf, 20, active_faults);
    _mav_put_uint8_t(buf, 24, valid_fields);
    _mav_put_uint8_t(buf, 25, flight_phase);
    _mav_put_uint8_t(buf, 26, logging_status);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN);
#else
    mavlink_hpt_system_status_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.battery_voltage_v = battery_voltage_v;
    packet.board_temperature_c = board_temperature_c;
    packet.active_faults = active_faults;
    packet.valid_fields = valid_fields;
    packet.flight_phase = flight_phase;
    packet.logging_status = logging_status;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_SYSTEM_STATUS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_MIN_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_CRC);
}

/**
 * @brief Pack a hpt_system_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Snapshot time, microseconds since boot.
 * @param valid_fields  SystemStatus::ValidField bits.
 * @param flight_phase  Current flight phase.
 * @param logging_status  Onboard logging status.
 * @param battery_voltage_v [V] Battery voltage.
 * @param board_temperature_c [degC] Board temperature.
 * @param active_faults  Combined FaultFlag bits.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_system_status_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t valid_fields, uint8_t flight_phase, uint8_t logging_status, float battery_voltage_v, float board_temperature_c, uint32_t active_faults)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, battery_voltage_v);
    _mav_put_float(buf, 16, board_temperature_c);
    _mav_put_uint32_t(buf, 20, active_faults);
    _mav_put_uint8_t(buf, 24, valid_fields);
    _mav_put_uint8_t(buf, 25, flight_phase);
    _mav_put_uint8_t(buf, 26, logging_status);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN);
#else
    mavlink_hpt_system_status_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.battery_voltage_v = battery_voltage_v;
    packet.board_temperature_c = board_temperature_c;
    packet.active_faults = active_faults;
    packet.valid_fields = valid_fields;
    packet.flight_phase = flight_phase;
    packet.logging_status = logging_status;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_SYSTEM_STATUS;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_MIN_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_MIN_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN);
#endif
}

/**
 * @brief Pack a hpt_system_status message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Snapshot time, microseconds since boot.
 * @param valid_fields  SystemStatus::ValidField bits.
 * @param flight_phase  Current flight phase.
 * @param logging_status  Onboard logging status.
 * @param battery_voltage_v [V] Battery voltage.
 * @param board_temperature_c [degC] Board temperature.
 * @param active_faults  Combined FaultFlag bits.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_system_status_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t boot_id,uint64_t time_us,uint8_t valid_fields,uint8_t flight_phase,uint8_t logging_status,float battery_voltage_v,float board_temperature_c,uint32_t active_faults)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, battery_voltage_v);
    _mav_put_float(buf, 16, board_temperature_c);
    _mav_put_uint32_t(buf, 20, active_faults);
    _mav_put_uint8_t(buf, 24, valid_fields);
    _mav_put_uint8_t(buf, 25, flight_phase);
    _mav_put_uint8_t(buf, 26, logging_status);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN);
#else
    mavlink_hpt_system_status_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.battery_voltage_v = battery_voltage_v;
    packet.board_temperature_c = board_temperature_c;
    packet.active_faults = active_faults;
    packet.valid_fields = valid_fields;
    packet.flight_phase = flight_phase;
    packet.logging_status = logging_status;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_SYSTEM_STATUS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_MIN_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_CRC);
}

/**
 * @brief Encode a hpt_system_status struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param hpt_system_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_system_status_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_hpt_system_status_t* hpt_system_status)
{
    return mavlink_msg_hpt_system_status_pack(system_id, component_id, msg, hpt_system_status->boot_id, hpt_system_status->time_us, hpt_system_status->valid_fields, hpt_system_status->flight_phase, hpt_system_status->logging_status, hpt_system_status->battery_voltage_v, hpt_system_status->board_temperature_c, hpt_system_status->active_faults);
}

/**
 * @brief Encode a hpt_system_status struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param hpt_system_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_system_status_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_hpt_system_status_t* hpt_system_status)
{
    return mavlink_msg_hpt_system_status_pack_chan(system_id, component_id, chan, msg, hpt_system_status->boot_id, hpt_system_status->time_us, hpt_system_status->valid_fields, hpt_system_status->flight_phase, hpt_system_status->logging_status, hpt_system_status->battery_voltage_v, hpt_system_status->board_temperature_c, hpt_system_status->active_faults);
}

/**
 * @brief Encode a hpt_system_status struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param hpt_system_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_system_status_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_hpt_system_status_t* hpt_system_status)
{
    return mavlink_msg_hpt_system_status_pack_status(system_id, component_id, _status, msg,  hpt_system_status->boot_id, hpt_system_status->time_us, hpt_system_status->valid_fields, hpt_system_status->flight_phase, hpt_system_status->logging_status, hpt_system_status->battery_voltage_v, hpt_system_status->board_temperature_c, hpt_system_status->active_faults);
}

/**
 * @brief Send a hpt_system_status message
 * @param chan MAVLink channel to send the message
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Snapshot time, microseconds since boot.
 * @param valid_fields  SystemStatus::ValidField bits.
 * @param flight_phase  Current flight phase.
 * @param logging_status  Onboard logging status.
 * @param battery_voltage_v [V] Battery voltage.
 * @param board_temperature_c [degC] Board temperature.
 * @param active_faults  Combined FaultFlag bits.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_hpt_system_status_send(mavlink_channel_t chan, uint32_t boot_id, uint64_t time_us, uint8_t valid_fields, uint8_t flight_phase, uint8_t logging_status, float battery_voltage_v, float board_temperature_c, uint32_t active_faults)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, battery_voltage_v);
    _mav_put_float(buf, 16, board_temperature_c);
    _mav_put_uint32_t(buf, 20, active_faults);
    _mav_put_uint8_t(buf, 24, valid_fields);
    _mav_put_uint8_t(buf, 25, flight_phase);
    _mav_put_uint8_t(buf, 26, logging_status);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS, buf, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_MIN_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_CRC);
#else
    mavlink_hpt_system_status_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.battery_voltage_v = battery_voltage_v;
    packet.board_temperature_c = board_temperature_c;
    packet.active_faults = active_faults;
    packet.valid_fields = valid_fields;
    packet.flight_phase = flight_phase;
    packet.logging_status = logging_status;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS, (const char *)&packet, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_MIN_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_CRC);
#endif
}

/**
 * @brief Send a hpt_system_status message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_hpt_system_status_send_struct(mavlink_channel_t chan, const mavlink_hpt_system_status_t* hpt_system_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_hpt_system_status_send(chan, hpt_system_status->boot_id, hpt_system_status->time_us, hpt_system_status->valid_fields, hpt_system_status->flight_phase, hpt_system_status->logging_status, hpt_system_status->battery_voltage_v, hpt_system_status->board_temperature_c, hpt_system_status->active_faults);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS, (const char *)hpt_system_status, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_MIN_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_CRC);
#endif
}

#if MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_hpt_system_status_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t boot_id, uint64_t time_us, uint8_t valid_fields, uint8_t flight_phase, uint8_t logging_status, float battery_voltage_v, float board_temperature_c, uint32_t active_faults)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, battery_voltage_v);
    _mav_put_float(buf, 16, board_temperature_c);
    _mav_put_uint32_t(buf, 20, active_faults);
    _mav_put_uint8_t(buf, 24, valid_fields);
    _mav_put_uint8_t(buf, 25, flight_phase);
    _mav_put_uint8_t(buf, 26, logging_status);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS, buf, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_MIN_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_CRC);
#else
    mavlink_hpt_system_status_t *packet = (mavlink_hpt_system_status_t *)msgbuf;
    packet->time_us = time_us;
    packet->boot_id = boot_id;
    packet->battery_voltage_v = battery_voltage_v;
    packet->board_temperature_c = board_temperature_c;
    packet->active_faults = active_faults;
    packet->valid_fields = valid_fields;
    packet->flight_phase = flight_phase;
    packet->logging_status = logging_status;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS, (const char *)packet, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_MIN_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_CRC);
#endif
}
#endif

#endif

// MESSAGE HPT_SYSTEM_STATUS UNPACKING


/**
 * @brief Get field boot_id from hpt_system_status message
 *
 * @return  Changes on every flight-computer boot.
 */
static inline uint32_t mavlink_msg_hpt_system_status_get_boot_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  8);
}

/**
 * @brief Get field time_us from hpt_system_status message
 *
 * @return [us] Snapshot time, microseconds since boot.
 */
static inline uint64_t mavlink_msg_hpt_system_status_get_time_us(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  0);
}

/**
 * @brief Get field valid_fields from hpt_system_status message
 *
 * @return  SystemStatus::ValidField bits.
 */
static inline uint8_t mavlink_msg_hpt_system_status_get_valid_fields(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  24);
}

/**
 * @brief Get field flight_phase from hpt_system_status message
 *
 * @return  Current flight phase.
 */
static inline uint8_t mavlink_msg_hpt_system_status_get_flight_phase(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  25);
}

/**
 * @brief Get field logging_status from hpt_system_status message
 *
 * @return  Onboard logging status.
 */
static inline uint8_t mavlink_msg_hpt_system_status_get_logging_status(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  26);
}

/**
 * @brief Get field battery_voltage_v from hpt_system_status message
 *
 * @return [V] Battery voltage.
 */
static inline float mavlink_msg_hpt_system_status_get_battery_voltage_v(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field board_temperature_c from hpt_system_status message
 *
 * @return [degC] Board temperature.
 */
static inline float mavlink_msg_hpt_system_status_get_board_temperature_c(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field active_faults from hpt_system_status message
 *
 * @return  Combined FaultFlag bits.
 */
static inline uint32_t mavlink_msg_hpt_system_status_get_active_faults(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  20);
}

/**
 * @brief Decode a hpt_system_status message into a struct
 *
 * @param msg The message to decode
 * @param hpt_system_status C-struct to decode the message contents into
 */
static inline void mavlink_msg_hpt_system_status_decode(const mavlink_message_t* msg, mavlink_hpt_system_status_t* hpt_system_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    hpt_system_status->time_us = mavlink_msg_hpt_system_status_get_time_us(msg);
    hpt_system_status->boot_id = mavlink_msg_hpt_system_status_get_boot_id(msg);
    hpt_system_status->battery_voltage_v = mavlink_msg_hpt_system_status_get_battery_voltage_v(msg);
    hpt_system_status->board_temperature_c = mavlink_msg_hpt_system_status_get_board_temperature_c(msg);
    hpt_system_status->active_faults = mavlink_msg_hpt_system_status_get_active_faults(msg);
    hpt_system_status->valid_fields = mavlink_msg_hpt_system_status_get_valid_fields(msg);
    hpt_system_status->flight_phase = mavlink_msg_hpt_system_status_get_flight_phase(msg);
    hpt_system_status->logging_status = mavlink_msg_hpt_system_status_get_logging_status(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN? msg->len : MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN;
        memset(hpt_system_status, 0, MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_LEN);
    memcpy(hpt_system_status, _MAV_PAYLOAD(msg), len);
#endif
}
