#pragma once
// MESSAGE HPT_FLIGHT_EVENT PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_HPT_FLIGHT_EVENT 62008


typedef struct __mavlink_hpt_flight_event_t {
 uint64_t time_us; /*< [us] Occurrence time, microseconds since boot.*/
 uint32_t boot_id; /*<  Changes on every flight-computer boot.*/
 uint32_t event_id; /*<  Unique per boot and sender. Retransmissions keep the same id and time.*/
 uint32_t affected_faults; /*<  Fault bits for FaultRaised/FaultCleared; 0 otherwise.*/
 uint8_t event_type; /*<  Which event this is.*/
} mavlink_hpt_flight_event_t;

#define MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN 21
#define MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_MIN_LEN 21
#define MAVLINK_MSG_ID_62008_LEN 21
#define MAVLINK_MSG_ID_62008_MIN_LEN 21

#define MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_CRC 100
#define MAVLINK_MSG_ID_62008_CRC 100



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_HPT_FLIGHT_EVENT { \
    62008, \
    "HPT_FLIGHT_EVENT", \
    5, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_flight_event_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_flight_event_t, time_us) }, \
         { "event_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 12, offsetof(mavlink_hpt_flight_event_t, event_id) }, \
         { "event_type", NULL, MAVLINK_TYPE_UINT8_T, 0, 20, offsetof(mavlink_hpt_flight_event_t, event_type) }, \
         { "affected_faults", NULL, MAVLINK_TYPE_UINT32_T, 0, 16, offsetof(mavlink_hpt_flight_event_t, affected_faults) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_HPT_FLIGHT_EVENT { \
    "HPT_FLIGHT_EVENT", \
    5, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_flight_event_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_flight_event_t, time_us) }, \
         { "event_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 12, offsetof(mavlink_hpt_flight_event_t, event_id) }, \
         { "event_type", NULL, MAVLINK_TYPE_UINT8_T, 0, 20, offsetof(mavlink_hpt_flight_event_t, event_type) }, \
         { "affected_faults", NULL, MAVLINK_TYPE_UINT32_T, 0, 16, offsetof(mavlink_hpt_flight_event_t, affected_faults) }, \
         } \
}
#endif

/**
 * @brief Pack a hpt_flight_event message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Occurrence time, microseconds since boot.
 * @param event_id  Unique per boot and sender. Retransmissions keep the same id and time.
 * @param event_type  Which event this is.
 * @param affected_faults  Fault bits for FaultRaised/FaultCleared; 0 otherwise.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_flight_event_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint32_t event_id, uint8_t event_type, uint32_t affected_faults)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_uint32_t(buf, 12, event_id);
    _mav_put_uint32_t(buf, 16, affected_faults);
    _mav_put_uint8_t(buf, 20, event_type);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN);
#else
    mavlink_hpt_flight_event_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.event_id = event_id;
    packet.affected_faults = affected_faults;
    packet.event_type = event_type;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_FLIGHT_EVENT;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_MIN_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_CRC);
}

/**
 * @brief Pack a hpt_flight_event message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Occurrence time, microseconds since boot.
 * @param event_id  Unique per boot and sender. Retransmissions keep the same id and time.
 * @param event_type  Which event this is.
 * @param affected_faults  Fault bits for FaultRaised/FaultCleared; 0 otherwise.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_flight_event_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint32_t event_id, uint8_t event_type, uint32_t affected_faults)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_uint32_t(buf, 12, event_id);
    _mav_put_uint32_t(buf, 16, affected_faults);
    _mav_put_uint8_t(buf, 20, event_type);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN);
#else
    mavlink_hpt_flight_event_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.event_id = event_id;
    packet.affected_faults = affected_faults;
    packet.event_type = event_type;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_FLIGHT_EVENT;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_MIN_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_MIN_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN);
#endif
}

/**
 * @brief Pack a hpt_flight_event message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Occurrence time, microseconds since boot.
 * @param event_id  Unique per boot and sender. Retransmissions keep the same id and time.
 * @param event_type  Which event this is.
 * @param affected_faults  Fault bits for FaultRaised/FaultCleared; 0 otherwise.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_flight_event_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t boot_id,uint64_t time_us,uint32_t event_id,uint8_t event_type,uint32_t affected_faults)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_uint32_t(buf, 12, event_id);
    _mav_put_uint32_t(buf, 16, affected_faults);
    _mav_put_uint8_t(buf, 20, event_type);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN);
#else
    mavlink_hpt_flight_event_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.event_id = event_id;
    packet.affected_faults = affected_faults;
    packet.event_type = event_type;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_FLIGHT_EVENT;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_MIN_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_CRC);
}

/**
 * @brief Encode a hpt_flight_event struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param hpt_flight_event C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_flight_event_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_hpt_flight_event_t* hpt_flight_event)
{
    return mavlink_msg_hpt_flight_event_pack(system_id, component_id, msg, hpt_flight_event->boot_id, hpt_flight_event->time_us, hpt_flight_event->event_id, hpt_flight_event->event_type, hpt_flight_event->affected_faults);
}

/**
 * @brief Encode a hpt_flight_event struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param hpt_flight_event C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_flight_event_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_hpt_flight_event_t* hpt_flight_event)
{
    return mavlink_msg_hpt_flight_event_pack_chan(system_id, component_id, chan, msg, hpt_flight_event->boot_id, hpt_flight_event->time_us, hpt_flight_event->event_id, hpt_flight_event->event_type, hpt_flight_event->affected_faults);
}

/**
 * @brief Encode a hpt_flight_event struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param hpt_flight_event C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_flight_event_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_hpt_flight_event_t* hpt_flight_event)
{
    return mavlink_msg_hpt_flight_event_pack_status(system_id, component_id, _status, msg,  hpt_flight_event->boot_id, hpt_flight_event->time_us, hpt_flight_event->event_id, hpt_flight_event->event_type, hpt_flight_event->affected_faults);
}

/**
 * @brief Send a hpt_flight_event message
 * @param chan MAVLink channel to send the message
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Occurrence time, microseconds since boot.
 * @param event_id  Unique per boot and sender. Retransmissions keep the same id and time.
 * @param event_type  Which event this is.
 * @param affected_faults  Fault bits for FaultRaised/FaultCleared; 0 otherwise.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_hpt_flight_event_send(mavlink_channel_t chan, uint32_t boot_id, uint64_t time_us, uint32_t event_id, uint8_t event_type, uint32_t affected_faults)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_uint32_t(buf, 12, event_id);
    _mav_put_uint32_t(buf, 16, affected_faults);
    _mav_put_uint8_t(buf, 20, event_type);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT, buf, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_MIN_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_CRC);
#else
    mavlink_hpt_flight_event_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.event_id = event_id;
    packet.affected_faults = affected_faults;
    packet.event_type = event_type;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT, (const char *)&packet, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_MIN_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_CRC);
#endif
}

/**
 * @brief Send a hpt_flight_event message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_hpt_flight_event_send_struct(mavlink_channel_t chan, const mavlink_hpt_flight_event_t* hpt_flight_event)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_hpt_flight_event_send(chan, hpt_flight_event->boot_id, hpt_flight_event->time_us, hpt_flight_event->event_id, hpt_flight_event->event_type, hpt_flight_event->affected_faults);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT, (const char *)hpt_flight_event, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_MIN_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_CRC);
#endif
}

#if MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_hpt_flight_event_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t boot_id, uint64_t time_us, uint32_t event_id, uint8_t event_type, uint32_t affected_faults)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_uint32_t(buf, 12, event_id);
    _mav_put_uint32_t(buf, 16, affected_faults);
    _mav_put_uint8_t(buf, 20, event_type);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT, buf, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_MIN_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_CRC);
#else
    mavlink_hpt_flight_event_t *packet = (mavlink_hpt_flight_event_t *)msgbuf;
    packet->time_us = time_us;
    packet->boot_id = boot_id;
    packet->event_id = event_id;
    packet->affected_faults = affected_faults;
    packet->event_type = event_type;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT, (const char *)packet, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_MIN_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_CRC);
#endif
}
#endif

#endif

// MESSAGE HPT_FLIGHT_EVENT UNPACKING


/**
 * @brief Get field boot_id from hpt_flight_event message
 *
 * @return  Changes on every flight-computer boot.
 */
static inline uint32_t mavlink_msg_hpt_flight_event_get_boot_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  8);
}

/**
 * @brief Get field time_us from hpt_flight_event message
 *
 * @return [us] Occurrence time, microseconds since boot.
 */
static inline uint64_t mavlink_msg_hpt_flight_event_get_time_us(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  0);
}

/**
 * @brief Get field event_id from hpt_flight_event message
 *
 * @return  Unique per boot and sender. Retransmissions keep the same id and time.
 */
static inline uint32_t mavlink_msg_hpt_flight_event_get_event_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  12);
}

/**
 * @brief Get field event_type from hpt_flight_event message
 *
 * @return  Which event this is.
 */
static inline uint8_t mavlink_msg_hpt_flight_event_get_event_type(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  20);
}

/**
 * @brief Get field affected_faults from hpt_flight_event message
 *
 * @return  Fault bits for FaultRaised/FaultCleared; 0 otherwise.
 */
static inline uint32_t mavlink_msg_hpt_flight_event_get_affected_faults(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  16);
}

/**
 * @brief Decode a hpt_flight_event message into a struct
 *
 * @param msg The message to decode
 * @param hpt_flight_event C-struct to decode the message contents into
 */
static inline void mavlink_msg_hpt_flight_event_decode(const mavlink_message_t* msg, mavlink_hpt_flight_event_t* hpt_flight_event)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    hpt_flight_event->time_us = mavlink_msg_hpt_flight_event_get_time_us(msg);
    hpt_flight_event->boot_id = mavlink_msg_hpt_flight_event_get_boot_id(msg);
    hpt_flight_event->event_id = mavlink_msg_hpt_flight_event_get_event_id(msg);
    hpt_flight_event->affected_faults = mavlink_msg_hpt_flight_event_get_affected_faults(msg);
    hpt_flight_event->event_type = mavlink_msg_hpt_flight_event_get_event_type(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN? msg->len : MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN;
        memset(hpt_flight_event, 0, MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_LEN);
    memcpy(hpt_flight_event, _MAV_PAYLOAD(msg), len);
#endif
}
