#pragma once
// MESSAGE HPT_ESTIMATE_UNCERTAINTY PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY 62001


typedef struct __mavlink_hpt_estimate_uncertainty_t {
 uint64_t time_us; /*< [us] Estimate time, monotonic microseconds since boot.*/
 uint32_t boot_id; /*<  Changes on every flight-computer boot.*/
 float position_std_enu_m_x; /*< [m] Position std dev, east.*/
 float position_std_enu_m_y; /*< [m] Position std dev, north.*/
 float position_std_enu_m_z; /*< [m] Position std dev, up.*/
 float velocity_std_enu_mps_x; /*< [m/s] Velocity std dev, east.*/
 float velocity_std_enu_mps_y; /*< [m/s] Velocity std dev, north.*/
 float velocity_std_enu_mps_z; /*< [m/s] Velocity std dev, up.*/
 float attitude_std_body_rad_x; /*< [rad] Small-angle attitude error, body X.*/
 float attitude_std_body_rad_y; /*< [rad] Small-angle attitude error, body Y.*/
 float attitude_std_body_rad_z; /*< [rad] Small-angle attitude error, body Z.*/
 uint8_t valid_fields; /*<  EstimatedState::ValidField bits.*/
} mavlink_hpt_estimate_uncertainty_t;

#define MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN 49
#define MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_MIN_LEN 49
#define MAVLINK_MSG_ID_62001_LEN 49
#define MAVLINK_MSG_ID_62001_MIN_LEN 49

#define MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_CRC 5
#define MAVLINK_MSG_ID_62001_CRC 5



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_HPT_ESTIMATE_UNCERTAINTY { \
    62001, \
    "HPT_ESTIMATE_UNCERTAINTY", \
    12, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_estimate_uncertainty_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_estimate_uncertainty_t, time_us) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 48, offsetof(mavlink_hpt_estimate_uncertainty_t, valid_fields) }, \
         { "position_std_enu_m_x", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_hpt_estimate_uncertainty_t, position_std_enu_m_x) }, \
         { "position_std_enu_m_y", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_hpt_estimate_uncertainty_t, position_std_enu_m_y) }, \
         { "position_std_enu_m_z", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_hpt_estimate_uncertainty_t, position_std_enu_m_z) }, \
         { "velocity_std_enu_mps_x", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_hpt_estimate_uncertainty_t, velocity_std_enu_mps_x) }, \
         { "velocity_std_enu_mps_y", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_hpt_estimate_uncertainty_t, velocity_std_enu_mps_y) }, \
         { "velocity_std_enu_mps_z", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_hpt_estimate_uncertainty_t, velocity_std_enu_mps_z) }, \
         { "attitude_std_body_rad_x", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_hpt_estimate_uncertainty_t, attitude_std_body_rad_x) }, \
         { "attitude_std_body_rad_y", NULL, MAVLINK_TYPE_FLOAT, 0, 40, offsetof(mavlink_hpt_estimate_uncertainty_t, attitude_std_body_rad_y) }, \
         { "attitude_std_body_rad_z", NULL, MAVLINK_TYPE_FLOAT, 0, 44, offsetof(mavlink_hpt_estimate_uncertainty_t, attitude_std_body_rad_z) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_HPT_ESTIMATE_UNCERTAINTY { \
    "HPT_ESTIMATE_UNCERTAINTY", \
    12, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_hpt_estimate_uncertainty_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_estimate_uncertainty_t, time_us) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 48, offsetof(mavlink_hpt_estimate_uncertainty_t, valid_fields) }, \
         { "position_std_enu_m_x", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_hpt_estimate_uncertainty_t, position_std_enu_m_x) }, \
         { "position_std_enu_m_y", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_hpt_estimate_uncertainty_t, position_std_enu_m_y) }, \
         { "position_std_enu_m_z", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_hpt_estimate_uncertainty_t, position_std_enu_m_z) }, \
         { "velocity_std_enu_mps_x", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_hpt_estimate_uncertainty_t, velocity_std_enu_mps_x) }, \
         { "velocity_std_enu_mps_y", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_hpt_estimate_uncertainty_t, velocity_std_enu_mps_y) }, \
         { "velocity_std_enu_mps_z", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_hpt_estimate_uncertainty_t, velocity_std_enu_mps_z) }, \
         { "attitude_std_body_rad_x", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_hpt_estimate_uncertainty_t, attitude_std_body_rad_x) }, \
         { "attitude_std_body_rad_y", NULL, MAVLINK_TYPE_FLOAT, 0, 40, offsetof(mavlink_hpt_estimate_uncertainty_t, attitude_std_body_rad_y) }, \
         { "attitude_std_body_rad_z", NULL, MAVLINK_TYPE_FLOAT, 0, 44, offsetof(mavlink_hpt_estimate_uncertainty_t, attitude_std_body_rad_z) }, \
         } \
}
#endif

/**
 * @brief Pack a hpt_estimate_uncertainty message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Estimate time, monotonic microseconds since boot.
 * @param valid_fields  EstimatedState::ValidField bits.
 * @param position_std_enu_m_x [m] Position std dev, east.
 * @param position_std_enu_m_y [m] Position std dev, north.
 * @param position_std_enu_m_z [m] Position std dev, up.
 * @param velocity_std_enu_mps_x [m/s] Velocity std dev, east.
 * @param velocity_std_enu_mps_y [m/s] Velocity std dev, north.
 * @param velocity_std_enu_mps_z [m/s] Velocity std dev, up.
 * @param attitude_std_body_rad_x [rad] Small-angle attitude error, body X.
 * @param attitude_std_body_rad_y [rad] Small-angle attitude error, body Y.
 * @param attitude_std_body_rad_z [rad] Small-angle attitude error, body Z.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_estimate_uncertainty_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t valid_fields, float position_std_enu_m_x, float position_std_enu_m_y, float position_std_enu_m_z, float velocity_std_enu_mps_x, float velocity_std_enu_mps_y, float velocity_std_enu_mps_z, float attitude_std_body_rad_x, float attitude_std_body_rad_y, float attitude_std_body_rad_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, position_std_enu_m_x);
    _mav_put_float(buf, 16, position_std_enu_m_y);
    _mav_put_float(buf, 20, position_std_enu_m_z);
    _mav_put_float(buf, 24, velocity_std_enu_mps_x);
    _mav_put_float(buf, 28, velocity_std_enu_mps_y);
    _mav_put_float(buf, 32, velocity_std_enu_mps_z);
    _mav_put_float(buf, 36, attitude_std_body_rad_x);
    _mav_put_float(buf, 40, attitude_std_body_rad_y);
    _mav_put_float(buf, 44, attitude_std_body_rad_z);
    _mav_put_uint8_t(buf, 48, valid_fields);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN);
#else
    mavlink_hpt_estimate_uncertainty_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.position_std_enu_m_x = position_std_enu_m_x;
    packet.position_std_enu_m_y = position_std_enu_m_y;
    packet.position_std_enu_m_z = position_std_enu_m_z;
    packet.velocity_std_enu_mps_x = velocity_std_enu_mps_x;
    packet.velocity_std_enu_mps_y = velocity_std_enu_mps_y;
    packet.velocity_std_enu_mps_z = velocity_std_enu_mps_z;
    packet.attitude_std_body_rad_x = attitude_std_body_rad_x;
    packet.attitude_std_body_rad_y = attitude_std_body_rad_y;
    packet.attitude_std_body_rad_z = attitude_std_body_rad_z;
    packet.valid_fields = valid_fields;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_CRC);
}

/**
 * @brief Pack a hpt_estimate_uncertainty message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Estimate time, monotonic microseconds since boot.
 * @param valid_fields  EstimatedState::ValidField bits.
 * @param position_std_enu_m_x [m] Position std dev, east.
 * @param position_std_enu_m_y [m] Position std dev, north.
 * @param position_std_enu_m_z [m] Position std dev, up.
 * @param velocity_std_enu_mps_x [m/s] Velocity std dev, east.
 * @param velocity_std_enu_mps_y [m/s] Velocity std dev, north.
 * @param velocity_std_enu_mps_z [m/s] Velocity std dev, up.
 * @param attitude_std_body_rad_x [rad] Small-angle attitude error, body X.
 * @param attitude_std_body_rad_y [rad] Small-angle attitude error, body Y.
 * @param attitude_std_body_rad_z [rad] Small-angle attitude error, body Z.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_estimate_uncertainty_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t valid_fields, float position_std_enu_m_x, float position_std_enu_m_y, float position_std_enu_m_z, float velocity_std_enu_mps_x, float velocity_std_enu_mps_y, float velocity_std_enu_mps_z, float attitude_std_body_rad_x, float attitude_std_body_rad_y, float attitude_std_body_rad_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, position_std_enu_m_x);
    _mav_put_float(buf, 16, position_std_enu_m_y);
    _mav_put_float(buf, 20, position_std_enu_m_z);
    _mav_put_float(buf, 24, velocity_std_enu_mps_x);
    _mav_put_float(buf, 28, velocity_std_enu_mps_y);
    _mav_put_float(buf, 32, velocity_std_enu_mps_z);
    _mav_put_float(buf, 36, attitude_std_body_rad_x);
    _mav_put_float(buf, 40, attitude_std_body_rad_y);
    _mav_put_float(buf, 44, attitude_std_body_rad_z);
    _mav_put_uint8_t(buf, 48, valid_fields);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN);
#else
    mavlink_hpt_estimate_uncertainty_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.position_std_enu_m_x = position_std_enu_m_x;
    packet.position_std_enu_m_y = position_std_enu_m_y;
    packet.position_std_enu_m_z = position_std_enu_m_z;
    packet.velocity_std_enu_mps_x = velocity_std_enu_mps_x;
    packet.velocity_std_enu_mps_y = velocity_std_enu_mps_y;
    packet.velocity_std_enu_mps_z = velocity_std_enu_mps_z;
    packet.attitude_std_body_rad_x = attitude_std_body_rad_x;
    packet.attitude_std_body_rad_y = attitude_std_body_rad_y;
    packet.attitude_std_body_rad_z = attitude_std_body_rad_z;
    packet.valid_fields = valid_fields;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN);
#endif
}

/**
 * @brief Pack a hpt_estimate_uncertainty message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Estimate time, monotonic microseconds since boot.
 * @param valid_fields  EstimatedState::ValidField bits.
 * @param position_std_enu_m_x [m] Position std dev, east.
 * @param position_std_enu_m_y [m] Position std dev, north.
 * @param position_std_enu_m_z [m] Position std dev, up.
 * @param velocity_std_enu_mps_x [m/s] Velocity std dev, east.
 * @param velocity_std_enu_mps_y [m/s] Velocity std dev, north.
 * @param velocity_std_enu_mps_z [m/s] Velocity std dev, up.
 * @param attitude_std_body_rad_x [rad] Small-angle attitude error, body X.
 * @param attitude_std_body_rad_y [rad] Small-angle attitude error, body Y.
 * @param attitude_std_body_rad_z [rad] Small-angle attitude error, body Z.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_estimate_uncertainty_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t boot_id,uint64_t time_us,uint8_t valid_fields,float position_std_enu_m_x,float position_std_enu_m_y,float position_std_enu_m_z,float velocity_std_enu_mps_x,float velocity_std_enu_mps_y,float velocity_std_enu_mps_z,float attitude_std_body_rad_x,float attitude_std_body_rad_y,float attitude_std_body_rad_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, position_std_enu_m_x);
    _mav_put_float(buf, 16, position_std_enu_m_y);
    _mav_put_float(buf, 20, position_std_enu_m_z);
    _mav_put_float(buf, 24, velocity_std_enu_mps_x);
    _mav_put_float(buf, 28, velocity_std_enu_mps_y);
    _mav_put_float(buf, 32, velocity_std_enu_mps_z);
    _mav_put_float(buf, 36, attitude_std_body_rad_x);
    _mav_put_float(buf, 40, attitude_std_body_rad_y);
    _mav_put_float(buf, 44, attitude_std_body_rad_z);
    _mav_put_uint8_t(buf, 48, valid_fields);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN);
#else
    mavlink_hpt_estimate_uncertainty_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.position_std_enu_m_x = position_std_enu_m_x;
    packet.position_std_enu_m_y = position_std_enu_m_y;
    packet.position_std_enu_m_z = position_std_enu_m_z;
    packet.velocity_std_enu_mps_x = velocity_std_enu_mps_x;
    packet.velocity_std_enu_mps_y = velocity_std_enu_mps_y;
    packet.velocity_std_enu_mps_z = velocity_std_enu_mps_z;
    packet.attitude_std_body_rad_x = attitude_std_body_rad_x;
    packet.attitude_std_body_rad_y = attitude_std_body_rad_y;
    packet.attitude_std_body_rad_z = attitude_std_body_rad_z;
    packet.valid_fields = valid_fields;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_CRC);
}

/**
 * @brief Encode a hpt_estimate_uncertainty struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param hpt_estimate_uncertainty C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_estimate_uncertainty_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_hpt_estimate_uncertainty_t* hpt_estimate_uncertainty)
{
    return mavlink_msg_hpt_estimate_uncertainty_pack(system_id, component_id, msg, hpt_estimate_uncertainty->boot_id, hpt_estimate_uncertainty->time_us, hpt_estimate_uncertainty->valid_fields, hpt_estimate_uncertainty->position_std_enu_m_x, hpt_estimate_uncertainty->position_std_enu_m_y, hpt_estimate_uncertainty->position_std_enu_m_z, hpt_estimate_uncertainty->velocity_std_enu_mps_x, hpt_estimate_uncertainty->velocity_std_enu_mps_y, hpt_estimate_uncertainty->velocity_std_enu_mps_z, hpt_estimate_uncertainty->attitude_std_body_rad_x, hpt_estimate_uncertainty->attitude_std_body_rad_y, hpt_estimate_uncertainty->attitude_std_body_rad_z);
}

/**
 * @brief Encode a hpt_estimate_uncertainty struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param hpt_estimate_uncertainty C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_estimate_uncertainty_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_hpt_estimate_uncertainty_t* hpt_estimate_uncertainty)
{
    return mavlink_msg_hpt_estimate_uncertainty_pack_chan(system_id, component_id, chan, msg, hpt_estimate_uncertainty->boot_id, hpt_estimate_uncertainty->time_us, hpt_estimate_uncertainty->valid_fields, hpt_estimate_uncertainty->position_std_enu_m_x, hpt_estimate_uncertainty->position_std_enu_m_y, hpt_estimate_uncertainty->position_std_enu_m_z, hpt_estimate_uncertainty->velocity_std_enu_mps_x, hpt_estimate_uncertainty->velocity_std_enu_mps_y, hpt_estimate_uncertainty->velocity_std_enu_mps_z, hpt_estimate_uncertainty->attitude_std_body_rad_x, hpt_estimate_uncertainty->attitude_std_body_rad_y, hpt_estimate_uncertainty->attitude_std_body_rad_z);
}

/**
 * @brief Encode a hpt_estimate_uncertainty struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param hpt_estimate_uncertainty C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_estimate_uncertainty_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_hpt_estimate_uncertainty_t* hpt_estimate_uncertainty)
{
    return mavlink_msg_hpt_estimate_uncertainty_pack_status(system_id, component_id, _status, msg,  hpt_estimate_uncertainty->boot_id, hpt_estimate_uncertainty->time_us, hpt_estimate_uncertainty->valid_fields, hpt_estimate_uncertainty->position_std_enu_m_x, hpt_estimate_uncertainty->position_std_enu_m_y, hpt_estimate_uncertainty->position_std_enu_m_z, hpt_estimate_uncertainty->velocity_std_enu_mps_x, hpt_estimate_uncertainty->velocity_std_enu_mps_y, hpt_estimate_uncertainty->velocity_std_enu_mps_z, hpt_estimate_uncertainty->attitude_std_body_rad_x, hpt_estimate_uncertainty->attitude_std_body_rad_y, hpt_estimate_uncertainty->attitude_std_body_rad_z);
}

/**
 * @brief Send a hpt_estimate_uncertainty message
 * @param chan MAVLink channel to send the message
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Estimate time, monotonic microseconds since boot.
 * @param valid_fields  EstimatedState::ValidField bits.
 * @param position_std_enu_m_x [m] Position std dev, east.
 * @param position_std_enu_m_y [m] Position std dev, north.
 * @param position_std_enu_m_z [m] Position std dev, up.
 * @param velocity_std_enu_mps_x [m/s] Velocity std dev, east.
 * @param velocity_std_enu_mps_y [m/s] Velocity std dev, north.
 * @param velocity_std_enu_mps_z [m/s] Velocity std dev, up.
 * @param attitude_std_body_rad_x [rad] Small-angle attitude error, body X.
 * @param attitude_std_body_rad_y [rad] Small-angle attitude error, body Y.
 * @param attitude_std_body_rad_z [rad] Small-angle attitude error, body Z.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_hpt_estimate_uncertainty_send(mavlink_channel_t chan, uint32_t boot_id, uint64_t time_us, uint8_t valid_fields, float position_std_enu_m_x, float position_std_enu_m_y, float position_std_enu_m_z, float velocity_std_enu_mps_x, float velocity_std_enu_mps_y, float velocity_std_enu_mps_z, float attitude_std_body_rad_x, float attitude_std_body_rad_y, float attitude_std_body_rad_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, position_std_enu_m_x);
    _mav_put_float(buf, 16, position_std_enu_m_y);
    _mav_put_float(buf, 20, position_std_enu_m_z);
    _mav_put_float(buf, 24, velocity_std_enu_mps_x);
    _mav_put_float(buf, 28, velocity_std_enu_mps_y);
    _mav_put_float(buf, 32, velocity_std_enu_mps_z);
    _mav_put_float(buf, 36, attitude_std_body_rad_x);
    _mav_put_float(buf, 40, attitude_std_body_rad_y);
    _mav_put_float(buf, 44, attitude_std_body_rad_z);
    _mav_put_uint8_t(buf, 48, valid_fields);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY, buf, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_CRC);
#else
    mavlink_hpt_estimate_uncertainty_t packet;
    packet.time_us = time_us;
    packet.boot_id = boot_id;
    packet.position_std_enu_m_x = position_std_enu_m_x;
    packet.position_std_enu_m_y = position_std_enu_m_y;
    packet.position_std_enu_m_z = position_std_enu_m_z;
    packet.velocity_std_enu_mps_x = velocity_std_enu_mps_x;
    packet.velocity_std_enu_mps_y = velocity_std_enu_mps_y;
    packet.velocity_std_enu_mps_z = velocity_std_enu_mps_z;
    packet.attitude_std_body_rad_x = attitude_std_body_rad_x;
    packet.attitude_std_body_rad_y = attitude_std_body_rad_y;
    packet.attitude_std_body_rad_z = attitude_std_body_rad_z;
    packet.valid_fields = valid_fields;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY, (const char *)&packet, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_CRC);
#endif
}

/**
 * @brief Send a hpt_estimate_uncertainty message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_hpt_estimate_uncertainty_send_struct(mavlink_channel_t chan, const mavlink_hpt_estimate_uncertainty_t* hpt_estimate_uncertainty)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_hpt_estimate_uncertainty_send(chan, hpt_estimate_uncertainty->boot_id, hpt_estimate_uncertainty->time_us, hpt_estimate_uncertainty->valid_fields, hpt_estimate_uncertainty->position_std_enu_m_x, hpt_estimate_uncertainty->position_std_enu_m_y, hpt_estimate_uncertainty->position_std_enu_m_z, hpt_estimate_uncertainty->velocity_std_enu_mps_x, hpt_estimate_uncertainty->velocity_std_enu_mps_y, hpt_estimate_uncertainty->velocity_std_enu_mps_z, hpt_estimate_uncertainty->attitude_std_body_rad_x, hpt_estimate_uncertainty->attitude_std_body_rad_y, hpt_estimate_uncertainty->attitude_std_body_rad_z);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY, (const char *)hpt_estimate_uncertainty, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_CRC);
#endif
}

#if MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_hpt_estimate_uncertainty_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t boot_id, uint64_t time_us, uint8_t valid_fields, float position_std_enu_m_x, float position_std_enu_m_y, float position_std_enu_m_z, float velocity_std_enu_mps_x, float velocity_std_enu_mps_y, float velocity_std_enu_mps_z, float attitude_std_body_rad_x, float attitude_std_body_rad_y, float attitude_std_body_rad_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_uint32_t(buf, 8, boot_id);
    _mav_put_float(buf, 12, position_std_enu_m_x);
    _mav_put_float(buf, 16, position_std_enu_m_y);
    _mav_put_float(buf, 20, position_std_enu_m_z);
    _mav_put_float(buf, 24, velocity_std_enu_mps_x);
    _mav_put_float(buf, 28, velocity_std_enu_mps_y);
    _mav_put_float(buf, 32, velocity_std_enu_mps_z);
    _mav_put_float(buf, 36, attitude_std_body_rad_x);
    _mav_put_float(buf, 40, attitude_std_body_rad_y);
    _mav_put_float(buf, 44, attitude_std_body_rad_z);
    _mav_put_uint8_t(buf, 48, valid_fields);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY, buf, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_CRC);
#else
    mavlink_hpt_estimate_uncertainty_t *packet = (mavlink_hpt_estimate_uncertainty_t *)msgbuf;
    packet->time_us = time_us;
    packet->boot_id = boot_id;
    packet->position_std_enu_m_x = position_std_enu_m_x;
    packet->position_std_enu_m_y = position_std_enu_m_y;
    packet->position_std_enu_m_z = position_std_enu_m_z;
    packet->velocity_std_enu_mps_x = velocity_std_enu_mps_x;
    packet->velocity_std_enu_mps_y = velocity_std_enu_mps_y;
    packet->velocity_std_enu_mps_z = velocity_std_enu_mps_z;
    packet->attitude_std_body_rad_x = attitude_std_body_rad_x;
    packet->attitude_std_body_rad_y = attitude_std_body_rad_y;
    packet->attitude_std_body_rad_z = attitude_std_body_rad_z;
    packet->valid_fields = valid_fields;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY, (const char *)packet, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_CRC);
#endif
}
#endif

#endif

// MESSAGE HPT_ESTIMATE_UNCERTAINTY UNPACKING


/**
 * @brief Get field boot_id from hpt_estimate_uncertainty message
 *
 * @return  Changes on every flight-computer boot.
 */
static inline uint32_t mavlink_msg_hpt_estimate_uncertainty_get_boot_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  8);
}

/**
 * @brief Get field time_us from hpt_estimate_uncertainty message
 *
 * @return [us] Estimate time, monotonic microseconds since boot.
 */
static inline uint64_t mavlink_msg_hpt_estimate_uncertainty_get_time_us(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  0);
}

/**
 * @brief Get field valid_fields from hpt_estimate_uncertainty message
 *
 * @return  EstimatedState::ValidField bits.
 */
static inline uint8_t mavlink_msg_hpt_estimate_uncertainty_get_valid_fields(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  48);
}

/**
 * @brief Get field position_std_enu_m_x from hpt_estimate_uncertainty message
 *
 * @return [m] Position std dev, east.
 */
static inline float mavlink_msg_hpt_estimate_uncertainty_get_position_std_enu_m_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field position_std_enu_m_y from hpt_estimate_uncertainty message
 *
 * @return [m] Position std dev, north.
 */
static inline float mavlink_msg_hpt_estimate_uncertainty_get_position_std_enu_m_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field position_std_enu_m_z from hpt_estimate_uncertainty message
 *
 * @return [m] Position std dev, up.
 */
static inline float mavlink_msg_hpt_estimate_uncertainty_get_position_std_enu_m_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Get field velocity_std_enu_mps_x from hpt_estimate_uncertainty message
 *
 * @return [m/s] Velocity std dev, east.
 */
static inline float mavlink_msg_hpt_estimate_uncertainty_get_velocity_std_enu_mps_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  24);
}

/**
 * @brief Get field velocity_std_enu_mps_y from hpt_estimate_uncertainty message
 *
 * @return [m/s] Velocity std dev, north.
 */
static inline float mavlink_msg_hpt_estimate_uncertainty_get_velocity_std_enu_mps_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  28);
}

/**
 * @brief Get field velocity_std_enu_mps_z from hpt_estimate_uncertainty message
 *
 * @return [m/s] Velocity std dev, up.
 */
static inline float mavlink_msg_hpt_estimate_uncertainty_get_velocity_std_enu_mps_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  32);
}

/**
 * @brief Get field attitude_std_body_rad_x from hpt_estimate_uncertainty message
 *
 * @return [rad] Small-angle attitude error, body X.
 */
static inline float mavlink_msg_hpt_estimate_uncertainty_get_attitude_std_body_rad_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  36);
}

/**
 * @brief Get field attitude_std_body_rad_y from hpt_estimate_uncertainty message
 *
 * @return [rad] Small-angle attitude error, body Y.
 */
static inline float mavlink_msg_hpt_estimate_uncertainty_get_attitude_std_body_rad_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  40);
}

/**
 * @brief Get field attitude_std_body_rad_z from hpt_estimate_uncertainty message
 *
 * @return [rad] Small-angle attitude error, body Z.
 */
static inline float mavlink_msg_hpt_estimate_uncertainty_get_attitude_std_body_rad_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  44);
}

/**
 * @brief Decode a hpt_estimate_uncertainty message into a struct
 *
 * @param msg The message to decode
 * @param hpt_estimate_uncertainty C-struct to decode the message contents into
 */
static inline void mavlink_msg_hpt_estimate_uncertainty_decode(const mavlink_message_t* msg, mavlink_hpt_estimate_uncertainty_t* hpt_estimate_uncertainty)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    hpt_estimate_uncertainty->time_us = mavlink_msg_hpt_estimate_uncertainty_get_time_us(msg);
    hpt_estimate_uncertainty->boot_id = mavlink_msg_hpt_estimate_uncertainty_get_boot_id(msg);
    hpt_estimate_uncertainty->position_std_enu_m_x = mavlink_msg_hpt_estimate_uncertainty_get_position_std_enu_m_x(msg);
    hpt_estimate_uncertainty->position_std_enu_m_y = mavlink_msg_hpt_estimate_uncertainty_get_position_std_enu_m_y(msg);
    hpt_estimate_uncertainty->position_std_enu_m_z = mavlink_msg_hpt_estimate_uncertainty_get_position_std_enu_m_z(msg);
    hpt_estimate_uncertainty->velocity_std_enu_mps_x = mavlink_msg_hpt_estimate_uncertainty_get_velocity_std_enu_mps_x(msg);
    hpt_estimate_uncertainty->velocity_std_enu_mps_y = mavlink_msg_hpt_estimate_uncertainty_get_velocity_std_enu_mps_y(msg);
    hpt_estimate_uncertainty->velocity_std_enu_mps_z = mavlink_msg_hpt_estimate_uncertainty_get_velocity_std_enu_mps_z(msg);
    hpt_estimate_uncertainty->attitude_std_body_rad_x = mavlink_msg_hpt_estimate_uncertainty_get_attitude_std_body_rad_x(msg);
    hpt_estimate_uncertainty->attitude_std_body_rad_y = mavlink_msg_hpt_estimate_uncertainty_get_attitude_std_body_rad_y(msg);
    hpt_estimate_uncertainty->attitude_std_body_rad_z = mavlink_msg_hpt_estimate_uncertainty_get_attitude_std_body_rad_z(msg);
    hpt_estimate_uncertainty->valid_fields = mavlink_msg_hpt_estimate_uncertainty_get_valid_fields(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN? msg->len : MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN;
        memset(hpt_estimate_uncertainty, 0, MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_LEN);
    memcpy(hpt_estimate_uncertainty, _MAV_PAYLOAD(msg), len);
#endif
}
