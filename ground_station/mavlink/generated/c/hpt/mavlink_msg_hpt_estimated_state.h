#pragma once
// MESSAGE HPT_ESTIMATED_STATE PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_HPT_ESTIMATED_STATE 62000


typedef struct __mavlink_hpt_estimated_state_t {
 uint64_t time_us; /*< [us] Estimate time, monotonic microseconds since boot.*/
 double position_latitude_deg; /*< [deg] WGS84 latitude.*/
 double position_longitude_deg; /*< [deg] WGS84 longitude.*/
 uint32_t boot_id; /*<  Changes on every flight-computer boot.*/
 float position_height_ellipsoid_m; /*< [m] Height above the WGS84 ellipsoid (not MSL, not AGL).*/
 float velocity_enu_east_mps; /*< [m/s] Launch-site ENU velocity, east.*/
 float velocity_enu_north_mps; /*< [m/s] Launch-site ENU velocity, north.*/
 float velocity_enu_up_mps; /*< [m/s] Launch-site ENU velocity, up.*/
 float attitude_body_to_enu_w; /*<  Body-to-ENU unit Hamilton quaternion, w. v_enu = R(q) * v_body.*/
 float attitude_body_to_enu_x; /*<  Quaternion x.*/
 float attitude_body_to_enu_y; /*<  Quaternion y.*/
 float attitude_body_to_enu_z; /*<  Quaternion z.*/
 float angular_velocity_body_radps_x; /*< [rad/s] Bias-corrected body rate, X.*/
 float angular_velocity_body_radps_y; /*< [rad/s] Bias-corrected body rate, Y.*/
 float angular_velocity_body_radps_z; /*< [rad/s] Bias-corrected body rate, Z (+Z out the nose).*/
 uint8_t valid_fields; /*<  EstimatedState::ValidField bits.*/
 uint8_t status; /*<  Estimator status.*/
} mavlink_hpt_estimated_state_t;

#define MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN 74
#define MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_MIN_LEN 74
#define MAVLINK_MSG_ID_62000_LEN 74
#define MAVLINK_MSG_ID_62000_MIN_LEN 74

#define MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_CRC 234
#define MAVLINK_MSG_ID_62000_CRC 234



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_HPT_ESTIMATED_STATE { \
    62000, \
    "HPT_ESTIMATED_STATE", \
    17, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 24, offsetof(mavlink_hpt_estimated_state_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_estimated_state_t, time_us) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 72, offsetof(mavlink_hpt_estimated_state_t, valid_fields) }, \
         { "status", NULL, MAVLINK_TYPE_UINT8_T, 0, 73, offsetof(mavlink_hpt_estimated_state_t, status) }, \
         { "position_latitude_deg", NULL, MAVLINK_TYPE_DOUBLE, 0, 8, offsetof(mavlink_hpt_estimated_state_t, position_latitude_deg) }, \
         { "position_longitude_deg", NULL, MAVLINK_TYPE_DOUBLE, 0, 16, offsetof(mavlink_hpt_estimated_state_t, position_longitude_deg) }, \
         { "position_height_ellipsoid_m", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_hpt_estimated_state_t, position_height_ellipsoid_m) }, \
         { "velocity_enu_east_mps", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_hpt_estimated_state_t, velocity_enu_east_mps) }, \
         { "velocity_enu_north_mps", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_hpt_estimated_state_t, velocity_enu_north_mps) }, \
         { "velocity_enu_up_mps", NULL, MAVLINK_TYPE_FLOAT, 0, 40, offsetof(mavlink_hpt_estimated_state_t, velocity_enu_up_mps) }, \
         { "attitude_body_to_enu_w", NULL, MAVLINK_TYPE_FLOAT, 0, 44, offsetof(mavlink_hpt_estimated_state_t, attitude_body_to_enu_w) }, \
         { "attitude_body_to_enu_x", NULL, MAVLINK_TYPE_FLOAT, 0, 48, offsetof(mavlink_hpt_estimated_state_t, attitude_body_to_enu_x) }, \
         { "attitude_body_to_enu_y", NULL, MAVLINK_TYPE_FLOAT, 0, 52, offsetof(mavlink_hpt_estimated_state_t, attitude_body_to_enu_y) }, \
         { "attitude_body_to_enu_z", NULL, MAVLINK_TYPE_FLOAT, 0, 56, offsetof(mavlink_hpt_estimated_state_t, attitude_body_to_enu_z) }, \
         { "angular_velocity_body_radps_x", NULL, MAVLINK_TYPE_FLOAT, 0, 60, offsetof(mavlink_hpt_estimated_state_t, angular_velocity_body_radps_x) }, \
         { "angular_velocity_body_radps_y", NULL, MAVLINK_TYPE_FLOAT, 0, 64, offsetof(mavlink_hpt_estimated_state_t, angular_velocity_body_radps_y) }, \
         { "angular_velocity_body_radps_z", NULL, MAVLINK_TYPE_FLOAT, 0, 68, offsetof(mavlink_hpt_estimated_state_t, angular_velocity_body_radps_z) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_HPT_ESTIMATED_STATE { \
    "HPT_ESTIMATED_STATE", \
    17, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 24, offsetof(mavlink_hpt_estimated_state_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_estimated_state_t, time_us) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 72, offsetof(mavlink_hpt_estimated_state_t, valid_fields) }, \
         { "status", NULL, MAVLINK_TYPE_UINT8_T, 0, 73, offsetof(mavlink_hpt_estimated_state_t, status) }, \
         { "position_latitude_deg", NULL, MAVLINK_TYPE_DOUBLE, 0, 8, offsetof(mavlink_hpt_estimated_state_t, position_latitude_deg) }, \
         { "position_longitude_deg", NULL, MAVLINK_TYPE_DOUBLE, 0, 16, offsetof(mavlink_hpt_estimated_state_t, position_longitude_deg) }, \
         { "position_height_ellipsoid_m", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_hpt_estimated_state_t, position_height_ellipsoid_m) }, \
         { "velocity_enu_east_mps", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_hpt_estimated_state_t, velocity_enu_east_mps) }, \
         { "velocity_enu_north_mps", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_hpt_estimated_state_t, velocity_enu_north_mps) }, \
         { "velocity_enu_up_mps", NULL, MAVLINK_TYPE_FLOAT, 0, 40, offsetof(mavlink_hpt_estimated_state_t, velocity_enu_up_mps) }, \
         { "attitude_body_to_enu_w", NULL, MAVLINK_TYPE_FLOAT, 0, 44, offsetof(mavlink_hpt_estimated_state_t, attitude_body_to_enu_w) }, \
         { "attitude_body_to_enu_x", NULL, MAVLINK_TYPE_FLOAT, 0, 48, offsetof(mavlink_hpt_estimated_state_t, attitude_body_to_enu_x) }, \
         { "attitude_body_to_enu_y", NULL, MAVLINK_TYPE_FLOAT, 0, 52, offsetof(mavlink_hpt_estimated_state_t, attitude_body_to_enu_y) }, \
         { "attitude_body_to_enu_z", NULL, MAVLINK_TYPE_FLOAT, 0, 56, offsetof(mavlink_hpt_estimated_state_t, attitude_body_to_enu_z) }, \
         { "angular_velocity_body_radps_x", NULL, MAVLINK_TYPE_FLOAT, 0, 60, offsetof(mavlink_hpt_estimated_state_t, angular_velocity_body_radps_x) }, \
         { "angular_velocity_body_radps_y", NULL, MAVLINK_TYPE_FLOAT, 0, 64, offsetof(mavlink_hpt_estimated_state_t, angular_velocity_body_radps_y) }, \
         { "angular_velocity_body_radps_z", NULL, MAVLINK_TYPE_FLOAT, 0, 68, offsetof(mavlink_hpt_estimated_state_t, angular_velocity_body_radps_z) }, \
         } \
}
#endif

/**
 * @brief Pack a hpt_estimated_state message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Estimate time, monotonic microseconds since boot.
 * @param valid_fields  EstimatedState::ValidField bits.
 * @param status  Estimator status.
 * @param position_latitude_deg [deg] WGS84 latitude.
 * @param position_longitude_deg [deg] WGS84 longitude.
 * @param position_height_ellipsoid_m [m] Height above the WGS84 ellipsoid (not MSL, not AGL).
 * @param velocity_enu_east_mps [m/s] Launch-site ENU velocity, east.
 * @param velocity_enu_north_mps [m/s] Launch-site ENU velocity, north.
 * @param velocity_enu_up_mps [m/s] Launch-site ENU velocity, up.
 * @param attitude_body_to_enu_w  Body-to-ENU unit Hamilton quaternion, w. v_enu = R(q) * v_body.
 * @param attitude_body_to_enu_x  Quaternion x.
 * @param attitude_body_to_enu_y  Quaternion y.
 * @param attitude_body_to_enu_z  Quaternion z.
 * @param angular_velocity_body_radps_x [rad/s] Bias-corrected body rate, X.
 * @param angular_velocity_body_radps_y [rad/s] Bias-corrected body rate, Y.
 * @param angular_velocity_body_radps_z [rad/s] Bias-corrected body rate, Z (+Z out the nose).
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_estimated_state_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t valid_fields, uint8_t status, double position_latitude_deg, double position_longitude_deg, float position_height_ellipsoid_m, float velocity_enu_east_mps, float velocity_enu_north_mps, float velocity_enu_up_mps, float attitude_body_to_enu_w, float attitude_body_to_enu_x, float attitude_body_to_enu_y, float attitude_body_to_enu_z, float angular_velocity_body_radps_x, float angular_velocity_body_radps_y, float angular_velocity_body_radps_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_double(buf, 8, position_latitude_deg);
    _mav_put_double(buf, 16, position_longitude_deg);
    _mav_put_uint32_t(buf, 24, boot_id);
    _mav_put_float(buf, 28, position_height_ellipsoid_m);
    _mav_put_float(buf, 32, velocity_enu_east_mps);
    _mav_put_float(buf, 36, velocity_enu_north_mps);
    _mav_put_float(buf, 40, velocity_enu_up_mps);
    _mav_put_float(buf, 44, attitude_body_to_enu_w);
    _mav_put_float(buf, 48, attitude_body_to_enu_x);
    _mav_put_float(buf, 52, attitude_body_to_enu_y);
    _mav_put_float(buf, 56, attitude_body_to_enu_z);
    _mav_put_float(buf, 60, angular_velocity_body_radps_x);
    _mav_put_float(buf, 64, angular_velocity_body_radps_y);
    _mav_put_float(buf, 68, angular_velocity_body_radps_z);
    _mav_put_uint8_t(buf, 72, valid_fields);
    _mav_put_uint8_t(buf, 73, status);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN);
#else
    mavlink_hpt_estimated_state_t packet;
    packet.time_us = time_us;
    packet.position_latitude_deg = position_latitude_deg;
    packet.position_longitude_deg = position_longitude_deg;
    packet.boot_id = boot_id;
    packet.position_height_ellipsoid_m = position_height_ellipsoid_m;
    packet.velocity_enu_east_mps = velocity_enu_east_mps;
    packet.velocity_enu_north_mps = velocity_enu_north_mps;
    packet.velocity_enu_up_mps = velocity_enu_up_mps;
    packet.attitude_body_to_enu_w = attitude_body_to_enu_w;
    packet.attitude_body_to_enu_x = attitude_body_to_enu_x;
    packet.attitude_body_to_enu_y = attitude_body_to_enu_y;
    packet.attitude_body_to_enu_z = attitude_body_to_enu_z;
    packet.angular_velocity_body_radps_x = angular_velocity_body_radps_x;
    packet.angular_velocity_body_radps_y = angular_velocity_body_radps_y;
    packet.angular_velocity_body_radps_z = angular_velocity_body_radps_z;
    packet.valid_fields = valid_fields;
    packet.status = status;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_ESTIMATED_STATE;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_CRC);
}

/**
 * @brief Pack a hpt_estimated_state message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Estimate time, monotonic microseconds since boot.
 * @param valid_fields  EstimatedState::ValidField bits.
 * @param status  Estimator status.
 * @param position_latitude_deg [deg] WGS84 latitude.
 * @param position_longitude_deg [deg] WGS84 longitude.
 * @param position_height_ellipsoid_m [m] Height above the WGS84 ellipsoid (not MSL, not AGL).
 * @param velocity_enu_east_mps [m/s] Launch-site ENU velocity, east.
 * @param velocity_enu_north_mps [m/s] Launch-site ENU velocity, north.
 * @param velocity_enu_up_mps [m/s] Launch-site ENU velocity, up.
 * @param attitude_body_to_enu_w  Body-to-ENU unit Hamilton quaternion, w. v_enu = R(q) * v_body.
 * @param attitude_body_to_enu_x  Quaternion x.
 * @param attitude_body_to_enu_y  Quaternion y.
 * @param attitude_body_to_enu_z  Quaternion z.
 * @param angular_velocity_body_radps_x [rad/s] Bias-corrected body rate, X.
 * @param angular_velocity_body_radps_y [rad/s] Bias-corrected body rate, Y.
 * @param angular_velocity_body_radps_z [rad/s] Bias-corrected body rate, Z (+Z out the nose).
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_estimated_state_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t valid_fields, uint8_t status, double position_latitude_deg, double position_longitude_deg, float position_height_ellipsoid_m, float velocity_enu_east_mps, float velocity_enu_north_mps, float velocity_enu_up_mps, float attitude_body_to_enu_w, float attitude_body_to_enu_x, float attitude_body_to_enu_y, float attitude_body_to_enu_z, float angular_velocity_body_radps_x, float angular_velocity_body_radps_y, float angular_velocity_body_radps_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_double(buf, 8, position_latitude_deg);
    _mav_put_double(buf, 16, position_longitude_deg);
    _mav_put_uint32_t(buf, 24, boot_id);
    _mav_put_float(buf, 28, position_height_ellipsoid_m);
    _mav_put_float(buf, 32, velocity_enu_east_mps);
    _mav_put_float(buf, 36, velocity_enu_north_mps);
    _mav_put_float(buf, 40, velocity_enu_up_mps);
    _mav_put_float(buf, 44, attitude_body_to_enu_w);
    _mav_put_float(buf, 48, attitude_body_to_enu_x);
    _mav_put_float(buf, 52, attitude_body_to_enu_y);
    _mav_put_float(buf, 56, attitude_body_to_enu_z);
    _mav_put_float(buf, 60, angular_velocity_body_radps_x);
    _mav_put_float(buf, 64, angular_velocity_body_radps_y);
    _mav_put_float(buf, 68, angular_velocity_body_radps_z);
    _mav_put_uint8_t(buf, 72, valid_fields);
    _mav_put_uint8_t(buf, 73, status);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN);
#else
    mavlink_hpt_estimated_state_t packet;
    packet.time_us = time_us;
    packet.position_latitude_deg = position_latitude_deg;
    packet.position_longitude_deg = position_longitude_deg;
    packet.boot_id = boot_id;
    packet.position_height_ellipsoid_m = position_height_ellipsoid_m;
    packet.velocity_enu_east_mps = velocity_enu_east_mps;
    packet.velocity_enu_north_mps = velocity_enu_north_mps;
    packet.velocity_enu_up_mps = velocity_enu_up_mps;
    packet.attitude_body_to_enu_w = attitude_body_to_enu_w;
    packet.attitude_body_to_enu_x = attitude_body_to_enu_x;
    packet.attitude_body_to_enu_y = attitude_body_to_enu_y;
    packet.attitude_body_to_enu_z = attitude_body_to_enu_z;
    packet.angular_velocity_body_radps_x = angular_velocity_body_radps_x;
    packet.angular_velocity_body_radps_y = angular_velocity_body_radps_y;
    packet.angular_velocity_body_radps_z = angular_velocity_body_radps_z;
    packet.valid_fields = valid_fields;
    packet.status = status;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_ESTIMATED_STATE;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN);
#endif
}

/**
 * @brief Pack a hpt_estimated_state message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Estimate time, monotonic microseconds since boot.
 * @param valid_fields  EstimatedState::ValidField bits.
 * @param status  Estimator status.
 * @param position_latitude_deg [deg] WGS84 latitude.
 * @param position_longitude_deg [deg] WGS84 longitude.
 * @param position_height_ellipsoid_m [m] Height above the WGS84 ellipsoid (not MSL, not AGL).
 * @param velocity_enu_east_mps [m/s] Launch-site ENU velocity, east.
 * @param velocity_enu_north_mps [m/s] Launch-site ENU velocity, north.
 * @param velocity_enu_up_mps [m/s] Launch-site ENU velocity, up.
 * @param attitude_body_to_enu_w  Body-to-ENU unit Hamilton quaternion, w. v_enu = R(q) * v_body.
 * @param attitude_body_to_enu_x  Quaternion x.
 * @param attitude_body_to_enu_y  Quaternion y.
 * @param attitude_body_to_enu_z  Quaternion z.
 * @param angular_velocity_body_radps_x [rad/s] Bias-corrected body rate, X.
 * @param angular_velocity_body_radps_y [rad/s] Bias-corrected body rate, Y.
 * @param angular_velocity_body_radps_z [rad/s] Bias-corrected body rate, Z (+Z out the nose).
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_estimated_state_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t boot_id,uint64_t time_us,uint8_t valid_fields,uint8_t status,double position_latitude_deg,double position_longitude_deg,float position_height_ellipsoid_m,float velocity_enu_east_mps,float velocity_enu_north_mps,float velocity_enu_up_mps,float attitude_body_to_enu_w,float attitude_body_to_enu_x,float attitude_body_to_enu_y,float attitude_body_to_enu_z,float angular_velocity_body_radps_x,float angular_velocity_body_radps_y,float angular_velocity_body_radps_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_double(buf, 8, position_latitude_deg);
    _mav_put_double(buf, 16, position_longitude_deg);
    _mav_put_uint32_t(buf, 24, boot_id);
    _mav_put_float(buf, 28, position_height_ellipsoid_m);
    _mav_put_float(buf, 32, velocity_enu_east_mps);
    _mav_put_float(buf, 36, velocity_enu_north_mps);
    _mav_put_float(buf, 40, velocity_enu_up_mps);
    _mav_put_float(buf, 44, attitude_body_to_enu_w);
    _mav_put_float(buf, 48, attitude_body_to_enu_x);
    _mav_put_float(buf, 52, attitude_body_to_enu_y);
    _mav_put_float(buf, 56, attitude_body_to_enu_z);
    _mav_put_float(buf, 60, angular_velocity_body_radps_x);
    _mav_put_float(buf, 64, angular_velocity_body_radps_y);
    _mav_put_float(buf, 68, angular_velocity_body_radps_z);
    _mav_put_uint8_t(buf, 72, valid_fields);
    _mav_put_uint8_t(buf, 73, status);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN);
#else
    mavlink_hpt_estimated_state_t packet;
    packet.time_us = time_us;
    packet.position_latitude_deg = position_latitude_deg;
    packet.position_longitude_deg = position_longitude_deg;
    packet.boot_id = boot_id;
    packet.position_height_ellipsoid_m = position_height_ellipsoid_m;
    packet.velocity_enu_east_mps = velocity_enu_east_mps;
    packet.velocity_enu_north_mps = velocity_enu_north_mps;
    packet.velocity_enu_up_mps = velocity_enu_up_mps;
    packet.attitude_body_to_enu_w = attitude_body_to_enu_w;
    packet.attitude_body_to_enu_x = attitude_body_to_enu_x;
    packet.attitude_body_to_enu_y = attitude_body_to_enu_y;
    packet.attitude_body_to_enu_z = attitude_body_to_enu_z;
    packet.angular_velocity_body_radps_x = angular_velocity_body_radps_x;
    packet.angular_velocity_body_radps_y = angular_velocity_body_radps_y;
    packet.angular_velocity_body_radps_z = angular_velocity_body_radps_z;
    packet.valid_fields = valid_fields;
    packet.status = status;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_ESTIMATED_STATE;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_CRC);
}

/**
 * @brief Encode a hpt_estimated_state struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param hpt_estimated_state C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_estimated_state_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_hpt_estimated_state_t* hpt_estimated_state)
{
    return mavlink_msg_hpt_estimated_state_pack(system_id, component_id, msg, hpt_estimated_state->boot_id, hpt_estimated_state->time_us, hpt_estimated_state->valid_fields, hpt_estimated_state->status, hpt_estimated_state->position_latitude_deg, hpt_estimated_state->position_longitude_deg, hpt_estimated_state->position_height_ellipsoid_m, hpt_estimated_state->velocity_enu_east_mps, hpt_estimated_state->velocity_enu_north_mps, hpt_estimated_state->velocity_enu_up_mps, hpt_estimated_state->attitude_body_to_enu_w, hpt_estimated_state->attitude_body_to_enu_x, hpt_estimated_state->attitude_body_to_enu_y, hpt_estimated_state->attitude_body_to_enu_z, hpt_estimated_state->angular_velocity_body_radps_x, hpt_estimated_state->angular_velocity_body_radps_y, hpt_estimated_state->angular_velocity_body_radps_z);
}

/**
 * @brief Encode a hpt_estimated_state struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param hpt_estimated_state C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_estimated_state_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_hpt_estimated_state_t* hpt_estimated_state)
{
    return mavlink_msg_hpt_estimated_state_pack_chan(system_id, component_id, chan, msg, hpt_estimated_state->boot_id, hpt_estimated_state->time_us, hpt_estimated_state->valid_fields, hpt_estimated_state->status, hpt_estimated_state->position_latitude_deg, hpt_estimated_state->position_longitude_deg, hpt_estimated_state->position_height_ellipsoid_m, hpt_estimated_state->velocity_enu_east_mps, hpt_estimated_state->velocity_enu_north_mps, hpt_estimated_state->velocity_enu_up_mps, hpt_estimated_state->attitude_body_to_enu_w, hpt_estimated_state->attitude_body_to_enu_x, hpt_estimated_state->attitude_body_to_enu_y, hpt_estimated_state->attitude_body_to_enu_z, hpt_estimated_state->angular_velocity_body_radps_x, hpt_estimated_state->angular_velocity_body_radps_y, hpt_estimated_state->angular_velocity_body_radps_z);
}

/**
 * @brief Encode a hpt_estimated_state struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param hpt_estimated_state C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_estimated_state_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_hpt_estimated_state_t* hpt_estimated_state)
{
    return mavlink_msg_hpt_estimated_state_pack_status(system_id, component_id, _status, msg,  hpt_estimated_state->boot_id, hpt_estimated_state->time_us, hpt_estimated_state->valid_fields, hpt_estimated_state->status, hpt_estimated_state->position_latitude_deg, hpt_estimated_state->position_longitude_deg, hpt_estimated_state->position_height_ellipsoid_m, hpt_estimated_state->velocity_enu_east_mps, hpt_estimated_state->velocity_enu_north_mps, hpt_estimated_state->velocity_enu_up_mps, hpt_estimated_state->attitude_body_to_enu_w, hpt_estimated_state->attitude_body_to_enu_x, hpt_estimated_state->attitude_body_to_enu_y, hpt_estimated_state->attitude_body_to_enu_z, hpt_estimated_state->angular_velocity_body_radps_x, hpt_estimated_state->angular_velocity_body_radps_y, hpt_estimated_state->angular_velocity_body_radps_z);
}

/**
 * @brief Send a hpt_estimated_state message
 * @param chan MAVLink channel to send the message
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] Estimate time, monotonic microseconds since boot.
 * @param valid_fields  EstimatedState::ValidField bits.
 * @param status  Estimator status.
 * @param position_latitude_deg [deg] WGS84 latitude.
 * @param position_longitude_deg [deg] WGS84 longitude.
 * @param position_height_ellipsoid_m [m] Height above the WGS84 ellipsoid (not MSL, not AGL).
 * @param velocity_enu_east_mps [m/s] Launch-site ENU velocity, east.
 * @param velocity_enu_north_mps [m/s] Launch-site ENU velocity, north.
 * @param velocity_enu_up_mps [m/s] Launch-site ENU velocity, up.
 * @param attitude_body_to_enu_w  Body-to-ENU unit Hamilton quaternion, w. v_enu = R(q) * v_body.
 * @param attitude_body_to_enu_x  Quaternion x.
 * @param attitude_body_to_enu_y  Quaternion y.
 * @param attitude_body_to_enu_z  Quaternion z.
 * @param angular_velocity_body_radps_x [rad/s] Bias-corrected body rate, X.
 * @param angular_velocity_body_radps_y [rad/s] Bias-corrected body rate, Y.
 * @param angular_velocity_body_radps_z [rad/s] Bias-corrected body rate, Z (+Z out the nose).
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_hpt_estimated_state_send(mavlink_channel_t chan, uint32_t boot_id, uint64_t time_us, uint8_t valid_fields, uint8_t status, double position_latitude_deg, double position_longitude_deg, float position_height_ellipsoid_m, float velocity_enu_east_mps, float velocity_enu_north_mps, float velocity_enu_up_mps, float attitude_body_to_enu_w, float attitude_body_to_enu_x, float attitude_body_to_enu_y, float attitude_body_to_enu_z, float angular_velocity_body_radps_x, float angular_velocity_body_radps_y, float angular_velocity_body_radps_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_double(buf, 8, position_latitude_deg);
    _mav_put_double(buf, 16, position_longitude_deg);
    _mav_put_uint32_t(buf, 24, boot_id);
    _mav_put_float(buf, 28, position_height_ellipsoid_m);
    _mav_put_float(buf, 32, velocity_enu_east_mps);
    _mav_put_float(buf, 36, velocity_enu_north_mps);
    _mav_put_float(buf, 40, velocity_enu_up_mps);
    _mav_put_float(buf, 44, attitude_body_to_enu_w);
    _mav_put_float(buf, 48, attitude_body_to_enu_x);
    _mav_put_float(buf, 52, attitude_body_to_enu_y);
    _mav_put_float(buf, 56, attitude_body_to_enu_z);
    _mav_put_float(buf, 60, angular_velocity_body_radps_x);
    _mav_put_float(buf, 64, angular_velocity_body_radps_y);
    _mav_put_float(buf, 68, angular_velocity_body_radps_z);
    _mav_put_uint8_t(buf, 72, valid_fields);
    _mav_put_uint8_t(buf, 73, status);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE, buf, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_CRC);
#else
    mavlink_hpt_estimated_state_t packet;
    packet.time_us = time_us;
    packet.position_latitude_deg = position_latitude_deg;
    packet.position_longitude_deg = position_longitude_deg;
    packet.boot_id = boot_id;
    packet.position_height_ellipsoid_m = position_height_ellipsoid_m;
    packet.velocity_enu_east_mps = velocity_enu_east_mps;
    packet.velocity_enu_north_mps = velocity_enu_north_mps;
    packet.velocity_enu_up_mps = velocity_enu_up_mps;
    packet.attitude_body_to_enu_w = attitude_body_to_enu_w;
    packet.attitude_body_to_enu_x = attitude_body_to_enu_x;
    packet.attitude_body_to_enu_y = attitude_body_to_enu_y;
    packet.attitude_body_to_enu_z = attitude_body_to_enu_z;
    packet.angular_velocity_body_radps_x = angular_velocity_body_radps_x;
    packet.angular_velocity_body_radps_y = angular_velocity_body_radps_y;
    packet.angular_velocity_body_radps_z = angular_velocity_body_radps_z;
    packet.valid_fields = valid_fields;
    packet.status = status;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE, (const char *)&packet, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_CRC);
#endif
}

/**
 * @brief Send a hpt_estimated_state message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_hpt_estimated_state_send_struct(mavlink_channel_t chan, const mavlink_hpt_estimated_state_t* hpt_estimated_state)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_hpt_estimated_state_send(chan, hpt_estimated_state->boot_id, hpt_estimated_state->time_us, hpt_estimated_state->valid_fields, hpt_estimated_state->status, hpt_estimated_state->position_latitude_deg, hpt_estimated_state->position_longitude_deg, hpt_estimated_state->position_height_ellipsoid_m, hpt_estimated_state->velocity_enu_east_mps, hpt_estimated_state->velocity_enu_north_mps, hpt_estimated_state->velocity_enu_up_mps, hpt_estimated_state->attitude_body_to_enu_w, hpt_estimated_state->attitude_body_to_enu_x, hpt_estimated_state->attitude_body_to_enu_y, hpt_estimated_state->attitude_body_to_enu_z, hpt_estimated_state->angular_velocity_body_radps_x, hpt_estimated_state->angular_velocity_body_radps_y, hpt_estimated_state->angular_velocity_body_radps_z);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE, (const char *)hpt_estimated_state, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_CRC);
#endif
}

#if MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_hpt_estimated_state_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t boot_id, uint64_t time_us, uint8_t valid_fields, uint8_t status, double position_latitude_deg, double position_longitude_deg, float position_height_ellipsoid_m, float velocity_enu_east_mps, float velocity_enu_north_mps, float velocity_enu_up_mps, float attitude_body_to_enu_w, float attitude_body_to_enu_x, float attitude_body_to_enu_y, float attitude_body_to_enu_z, float angular_velocity_body_radps_x, float angular_velocity_body_radps_y, float angular_velocity_body_radps_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_double(buf, 8, position_latitude_deg);
    _mav_put_double(buf, 16, position_longitude_deg);
    _mav_put_uint32_t(buf, 24, boot_id);
    _mav_put_float(buf, 28, position_height_ellipsoid_m);
    _mav_put_float(buf, 32, velocity_enu_east_mps);
    _mav_put_float(buf, 36, velocity_enu_north_mps);
    _mav_put_float(buf, 40, velocity_enu_up_mps);
    _mav_put_float(buf, 44, attitude_body_to_enu_w);
    _mav_put_float(buf, 48, attitude_body_to_enu_x);
    _mav_put_float(buf, 52, attitude_body_to_enu_y);
    _mav_put_float(buf, 56, attitude_body_to_enu_z);
    _mav_put_float(buf, 60, angular_velocity_body_radps_x);
    _mav_put_float(buf, 64, angular_velocity_body_radps_y);
    _mav_put_float(buf, 68, angular_velocity_body_radps_z);
    _mav_put_uint8_t(buf, 72, valid_fields);
    _mav_put_uint8_t(buf, 73, status);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE, buf, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_CRC);
#else
    mavlink_hpt_estimated_state_t *packet = (mavlink_hpt_estimated_state_t *)msgbuf;
    packet->time_us = time_us;
    packet->position_latitude_deg = position_latitude_deg;
    packet->position_longitude_deg = position_longitude_deg;
    packet->boot_id = boot_id;
    packet->position_height_ellipsoid_m = position_height_ellipsoid_m;
    packet->velocity_enu_east_mps = velocity_enu_east_mps;
    packet->velocity_enu_north_mps = velocity_enu_north_mps;
    packet->velocity_enu_up_mps = velocity_enu_up_mps;
    packet->attitude_body_to_enu_w = attitude_body_to_enu_w;
    packet->attitude_body_to_enu_x = attitude_body_to_enu_x;
    packet->attitude_body_to_enu_y = attitude_body_to_enu_y;
    packet->attitude_body_to_enu_z = attitude_body_to_enu_z;
    packet->angular_velocity_body_radps_x = angular_velocity_body_radps_x;
    packet->angular_velocity_body_radps_y = angular_velocity_body_radps_y;
    packet->angular_velocity_body_radps_z = angular_velocity_body_radps_z;
    packet->valid_fields = valid_fields;
    packet->status = status;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE, (const char *)packet, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_MIN_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_CRC);
#endif
}
#endif

#endif

// MESSAGE HPT_ESTIMATED_STATE UNPACKING


/**
 * @brief Get field boot_id from hpt_estimated_state message
 *
 * @return  Changes on every flight-computer boot.
 */
static inline uint32_t mavlink_msg_hpt_estimated_state_get_boot_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  24);
}

/**
 * @brief Get field time_us from hpt_estimated_state message
 *
 * @return [us] Estimate time, monotonic microseconds since boot.
 */
static inline uint64_t mavlink_msg_hpt_estimated_state_get_time_us(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  0);
}

/**
 * @brief Get field valid_fields from hpt_estimated_state message
 *
 * @return  EstimatedState::ValidField bits.
 */
static inline uint8_t mavlink_msg_hpt_estimated_state_get_valid_fields(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  72);
}

/**
 * @brief Get field status from hpt_estimated_state message
 *
 * @return  Estimator status.
 */
static inline uint8_t mavlink_msg_hpt_estimated_state_get_status(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  73);
}

/**
 * @brief Get field position_latitude_deg from hpt_estimated_state message
 *
 * @return [deg] WGS84 latitude.
 */
static inline double mavlink_msg_hpt_estimated_state_get_position_latitude_deg(const mavlink_message_t* msg)
{
    return _MAV_RETURN_double(msg,  8);
}

/**
 * @brief Get field position_longitude_deg from hpt_estimated_state message
 *
 * @return [deg] WGS84 longitude.
 */
static inline double mavlink_msg_hpt_estimated_state_get_position_longitude_deg(const mavlink_message_t* msg)
{
    return _MAV_RETURN_double(msg,  16);
}

/**
 * @brief Get field position_height_ellipsoid_m from hpt_estimated_state message
 *
 * @return [m] Height above the WGS84 ellipsoid (not MSL, not AGL).
 */
static inline float mavlink_msg_hpt_estimated_state_get_position_height_ellipsoid_m(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  28);
}

/**
 * @brief Get field velocity_enu_east_mps from hpt_estimated_state message
 *
 * @return [m/s] Launch-site ENU velocity, east.
 */
static inline float mavlink_msg_hpt_estimated_state_get_velocity_enu_east_mps(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  32);
}

/**
 * @brief Get field velocity_enu_north_mps from hpt_estimated_state message
 *
 * @return [m/s] Launch-site ENU velocity, north.
 */
static inline float mavlink_msg_hpt_estimated_state_get_velocity_enu_north_mps(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  36);
}

/**
 * @brief Get field velocity_enu_up_mps from hpt_estimated_state message
 *
 * @return [m/s] Launch-site ENU velocity, up.
 */
static inline float mavlink_msg_hpt_estimated_state_get_velocity_enu_up_mps(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  40);
}

/**
 * @brief Get field attitude_body_to_enu_w from hpt_estimated_state message
 *
 * @return  Body-to-ENU unit Hamilton quaternion, w. v_enu = R(q) * v_body.
 */
static inline float mavlink_msg_hpt_estimated_state_get_attitude_body_to_enu_w(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  44);
}

/**
 * @brief Get field attitude_body_to_enu_x from hpt_estimated_state message
 *
 * @return  Quaternion x.
 */
static inline float mavlink_msg_hpt_estimated_state_get_attitude_body_to_enu_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  48);
}

/**
 * @brief Get field attitude_body_to_enu_y from hpt_estimated_state message
 *
 * @return  Quaternion y.
 */
static inline float mavlink_msg_hpt_estimated_state_get_attitude_body_to_enu_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  52);
}

/**
 * @brief Get field attitude_body_to_enu_z from hpt_estimated_state message
 *
 * @return  Quaternion z.
 */
static inline float mavlink_msg_hpt_estimated_state_get_attitude_body_to_enu_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  56);
}

/**
 * @brief Get field angular_velocity_body_radps_x from hpt_estimated_state message
 *
 * @return [rad/s] Bias-corrected body rate, X.
 */
static inline float mavlink_msg_hpt_estimated_state_get_angular_velocity_body_radps_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  60);
}

/**
 * @brief Get field angular_velocity_body_radps_y from hpt_estimated_state message
 *
 * @return [rad/s] Bias-corrected body rate, Y.
 */
static inline float mavlink_msg_hpt_estimated_state_get_angular_velocity_body_radps_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  64);
}

/**
 * @brief Get field angular_velocity_body_radps_z from hpt_estimated_state message
 *
 * @return [rad/s] Bias-corrected body rate, Z (+Z out the nose).
 */
static inline float mavlink_msg_hpt_estimated_state_get_angular_velocity_body_radps_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  68);
}

/**
 * @brief Decode a hpt_estimated_state message into a struct
 *
 * @param msg The message to decode
 * @param hpt_estimated_state C-struct to decode the message contents into
 */
static inline void mavlink_msg_hpt_estimated_state_decode(const mavlink_message_t* msg, mavlink_hpt_estimated_state_t* hpt_estimated_state)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    hpt_estimated_state->time_us = mavlink_msg_hpt_estimated_state_get_time_us(msg);
    hpt_estimated_state->position_latitude_deg = mavlink_msg_hpt_estimated_state_get_position_latitude_deg(msg);
    hpt_estimated_state->position_longitude_deg = mavlink_msg_hpt_estimated_state_get_position_longitude_deg(msg);
    hpt_estimated_state->boot_id = mavlink_msg_hpt_estimated_state_get_boot_id(msg);
    hpt_estimated_state->position_height_ellipsoid_m = mavlink_msg_hpt_estimated_state_get_position_height_ellipsoid_m(msg);
    hpt_estimated_state->velocity_enu_east_mps = mavlink_msg_hpt_estimated_state_get_velocity_enu_east_mps(msg);
    hpt_estimated_state->velocity_enu_north_mps = mavlink_msg_hpt_estimated_state_get_velocity_enu_north_mps(msg);
    hpt_estimated_state->velocity_enu_up_mps = mavlink_msg_hpt_estimated_state_get_velocity_enu_up_mps(msg);
    hpt_estimated_state->attitude_body_to_enu_w = mavlink_msg_hpt_estimated_state_get_attitude_body_to_enu_w(msg);
    hpt_estimated_state->attitude_body_to_enu_x = mavlink_msg_hpt_estimated_state_get_attitude_body_to_enu_x(msg);
    hpt_estimated_state->attitude_body_to_enu_y = mavlink_msg_hpt_estimated_state_get_attitude_body_to_enu_y(msg);
    hpt_estimated_state->attitude_body_to_enu_z = mavlink_msg_hpt_estimated_state_get_attitude_body_to_enu_z(msg);
    hpt_estimated_state->angular_velocity_body_radps_x = mavlink_msg_hpt_estimated_state_get_angular_velocity_body_radps_x(msg);
    hpt_estimated_state->angular_velocity_body_radps_y = mavlink_msg_hpt_estimated_state_get_angular_velocity_body_radps_y(msg);
    hpt_estimated_state->angular_velocity_body_radps_z = mavlink_msg_hpt_estimated_state_get_angular_velocity_body_radps_z(msg);
    hpt_estimated_state->valid_fields = mavlink_msg_hpt_estimated_state_get_valid_fields(msg);
    hpt_estimated_state->status = mavlink_msg_hpt_estimated_state_get_status(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN? msg->len : MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN;
        memset(hpt_estimated_state, 0, MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_LEN);
    memcpy(hpt_estimated_state, _MAV_PAYLOAD(msg), len);
#endif
}
