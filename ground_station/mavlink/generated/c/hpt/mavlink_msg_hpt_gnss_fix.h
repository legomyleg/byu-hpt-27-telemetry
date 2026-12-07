#pragma once
// MESSAGE HPT_GNSS_FIX PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_HPT_GNSS_FIX 62006


typedef struct __mavlink_hpt_gnss_fix_t {
 uint64_t time_us; /*< [us] GNSS solution epoch mapped to the boot clock.*/
 double position_latitude_deg; /*< [deg] WGS84 latitude.*/
 double position_longitude_deg; /*< [deg] WGS84 longitude.*/
 uint32_t boot_id; /*<  Changes on every flight-computer boot.*/
 float position_height_ellipsoid_m; /*< [m] WGS84 ellipsoid height.*/
 float velocity_enu_east_mps; /*< [m/s] ENU velocity, east.*/
 float velocity_enu_north_mps; /*< [m/s] ENU velocity, north.*/
 float velocity_enu_up_mps; /*< [m/s] ENU velocity, up.*/
 float position_std_enu_m_x; /*< [m] Position std dev, east.*/
 float position_std_enu_m_y; /*< [m] Position std dev, north.*/
 float position_std_enu_m_z; /*< [m] Position std dev, up (ignore without valid Height).*/
 float velocity_std_enu_mps_x; /*< [m/s] Velocity std dev, east.*/
 float velocity_std_enu_mps_y; /*< [m/s] Velocity std dev, north.*/
 float velocity_std_enu_mps_z; /*< [m/s] Velocity std dev, up.*/
 uint8_t sensor_id; /*<  Physical sensor.*/
 uint8_t valid_fields; /*<  GnssFix::ValidField bits.*/
 uint8_t fix_type; /*<  Fix quality.*/
 uint8_t satellites_used; /*<  Satellites used in the solution.*/
} mavlink_hpt_gnss_fix_t;

#define MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN 72
#define MAVLINK_MSG_ID_HPT_GNSS_FIX_MIN_LEN 72
#define MAVLINK_MSG_ID_62006_LEN 72
#define MAVLINK_MSG_ID_62006_MIN_LEN 72

#define MAVLINK_MSG_ID_HPT_GNSS_FIX_CRC 215
#define MAVLINK_MSG_ID_62006_CRC 215



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_HPT_GNSS_FIX { \
    62006, \
    "HPT_GNSS_FIX", \
    18, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 24, offsetof(mavlink_hpt_gnss_fix_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_gnss_fix_t, time_us) }, \
         { "sensor_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 68, offsetof(mavlink_hpt_gnss_fix_t, sensor_id) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 69, offsetof(mavlink_hpt_gnss_fix_t, valid_fields) }, \
         { "fix_type", NULL, MAVLINK_TYPE_UINT8_T, 0, 70, offsetof(mavlink_hpt_gnss_fix_t, fix_type) }, \
         { "satellites_used", NULL, MAVLINK_TYPE_UINT8_T, 0, 71, offsetof(mavlink_hpt_gnss_fix_t, satellites_used) }, \
         { "position_latitude_deg", NULL, MAVLINK_TYPE_DOUBLE, 0, 8, offsetof(mavlink_hpt_gnss_fix_t, position_latitude_deg) }, \
         { "position_longitude_deg", NULL, MAVLINK_TYPE_DOUBLE, 0, 16, offsetof(mavlink_hpt_gnss_fix_t, position_longitude_deg) }, \
         { "position_height_ellipsoid_m", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_hpt_gnss_fix_t, position_height_ellipsoid_m) }, \
         { "velocity_enu_east_mps", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_hpt_gnss_fix_t, velocity_enu_east_mps) }, \
         { "velocity_enu_north_mps", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_hpt_gnss_fix_t, velocity_enu_north_mps) }, \
         { "velocity_enu_up_mps", NULL, MAVLINK_TYPE_FLOAT, 0, 40, offsetof(mavlink_hpt_gnss_fix_t, velocity_enu_up_mps) }, \
         { "position_std_enu_m_x", NULL, MAVLINK_TYPE_FLOAT, 0, 44, offsetof(mavlink_hpt_gnss_fix_t, position_std_enu_m_x) }, \
         { "position_std_enu_m_y", NULL, MAVLINK_TYPE_FLOAT, 0, 48, offsetof(mavlink_hpt_gnss_fix_t, position_std_enu_m_y) }, \
         { "position_std_enu_m_z", NULL, MAVLINK_TYPE_FLOAT, 0, 52, offsetof(mavlink_hpt_gnss_fix_t, position_std_enu_m_z) }, \
         { "velocity_std_enu_mps_x", NULL, MAVLINK_TYPE_FLOAT, 0, 56, offsetof(mavlink_hpt_gnss_fix_t, velocity_std_enu_mps_x) }, \
         { "velocity_std_enu_mps_y", NULL, MAVLINK_TYPE_FLOAT, 0, 60, offsetof(mavlink_hpt_gnss_fix_t, velocity_std_enu_mps_y) }, \
         { "velocity_std_enu_mps_z", NULL, MAVLINK_TYPE_FLOAT, 0, 64, offsetof(mavlink_hpt_gnss_fix_t, velocity_std_enu_mps_z) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_HPT_GNSS_FIX { \
    "HPT_GNSS_FIX", \
    18, \
    {  { "boot_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 24, offsetof(mavlink_hpt_gnss_fix_t, boot_id) }, \
         { "time_us", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_hpt_gnss_fix_t, time_us) }, \
         { "sensor_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 68, offsetof(mavlink_hpt_gnss_fix_t, sensor_id) }, \
         { "valid_fields", NULL, MAVLINK_TYPE_UINT8_T, 0, 69, offsetof(mavlink_hpt_gnss_fix_t, valid_fields) }, \
         { "fix_type", NULL, MAVLINK_TYPE_UINT8_T, 0, 70, offsetof(mavlink_hpt_gnss_fix_t, fix_type) }, \
         { "satellites_used", NULL, MAVLINK_TYPE_UINT8_T, 0, 71, offsetof(mavlink_hpt_gnss_fix_t, satellites_used) }, \
         { "position_latitude_deg", NULL, MAVLINK_TYPE_DOUBLE, 0, 8, offsetof(mavlink_hpt_gnss_fix_t, position_latitude_deg) }, \
         { "position_longitude_deg", NULL, MAVLINK_TYPE_DOUBLE, 0, 16, offsetof(mavlink_hpt_gnss_fix_t, position_longitude_deg) }, \
         { "position_height_ellipsoid_m", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_hpt_gnss_fix_t, position_height_ellipsoid_m) }, \
         { "velocity_enu_east_mps", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_hpt_gnss_fix_t, velocity_enu_east_mps) }, \
         { "velocity_enu_north_mps", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_hpt_gnss_fix_t, velocity_enu_north_mps) }, \
         { "velocity_enu_up_mps", NULL, MAVLINK_TYPE_FLOAT, 0, 40, offsetof(mavlink_hpt_gnss_fix_t, velocity_enu_up_mps) }, \
         { "position_std_enu_m_x", NULL, MAVLINK_TYPE_FLOAT, 0, 44, offsetof(mavlink_hpt_gnss_fix_t, position_std_enu_m_x) }, \
         { "position_std_enu_m_y", NULL, MAVLINK_TYPE_FLOAT, 0, 48, offsetof(mavlink_hpt_gnss_fix_t, position_std_enu_m_y) }, \
         { "position_std_enu_m_z", NULL, MAVLINK_TYPE_FLOAT, 0, 52, offsetof(mavlink_hpt_gnss_fix_t, position_std_enu_m_z) }, \
         { "velocity_std_enu_mps_x", NULL, MAVLINK_TYPE_FLOAT, 0, 56, offsetof(mavlink_hpt_gnss_fix_t, velocity_std_enu_mps_x) }, \
         { "velocity_std_enu_mps_y", NULL, MAVLINK_TYPE_FLOAT, 0, 60, offsetof(mavlink_hpt_gnss_fix_t, velocity_std_enu_mps_y) }, \
         { "velocity_std_enu_mps_z", NULL, MAVLINK_TYPE_FLOAT, 0, 64, offsetof(mavlink_hpt_gnss_fix_t, velocity_std_enu_mps_z) }, \
         } \
}
#endif

/**
 * @brief Pack a hpt_gnss_fix message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] GNSS solution epoch mapped to the boot clock.
 * @param sensor_id  Physical sensor.
 * @param valid_fields  GnssFix::ValidField bits.
 * @param fix_type  Fix quality.
 * @param satellites_used  Satellites used in the solution.
 * @param position_latitude_deg [deg] WGS84 latitude.
 * @param position_longitude_deg [deg] WGS84 longitude.
 * @param position_height_ellipsoid_m [m] WGS84 ellipsoid height.
 * @param velocity_enu_east_mps [m/s] ENU velocity, east.
 * @param velocity_enu_north_mps [m/s] ENU velocity, north.
 * @param velocity_enu_up_mps [m/s] ENU velocity, up.
 * @param position_std_enu_m_x [m] Position std dev, east.
 * @param position_std_enu_m_y [m] Position std dev, north.
 * @param position_std_enu_m_z [m] Position std dev, up (ignore without valid Height).
 * @param velocity_std_enu_mps_x [m/s] Velocity std dev, east.
 * @param velocity_std_enu_mps_y [m/s] Velocity std dev, north.
 * @param velocity_std_enu_mps_z [m/s] Velocity std dev, up.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_gnss_fix_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, uint8_t fix_type, uint8_t satellites_used, double position_latitude_deg, double position_longitude_deg, float position_height_ellipsoid_m, float velocity_enu_east_mps, float velocity_enu_north_mps, float velocity_enu_up_mps, float position_std_enu_m_x, float position_std_enu_m_y, float position_std_enu_m_z, float velocity_std_enu_mps_x, float velocity_std_enu_mps_y, float velocity_std_enu_mps_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_double(buf, 8, position_latitude_deg);
    _mav_put_double(buf, 16, position_longitude_deg);
    _mav_put_uint32_t(buf, 24, boot_id);
    _mav_put_float(buf, 28, position_height_ellipsoid_m);
    _mav_put_float(buf, 32, velocity_enu_east_mps);
    _mav_put_float(buf, 36, velocity_enu_north_mps);
    _mav_put_float(buf, 40, velocity_enu_up_mps);
    _mav_put_float(buf, 44, position_std_enu_m_x);
    _mav_put_float(buf, 48, position_std_enu_m_y);
    _mav_put_float(buf, 52, position_std_enu_m_z);
    _mav_put_float(buf, 56, velocity_std_enu_mps_x);
    _mav_put_float(buf, 60, velocity_std_enu_mps_y);
    _mav_put_float(buf, 64, velocity_std_enu_mps_z);
    _mav_put_uint8_t(buf, 68, sensor_id);
    _mav_put_uint8_t(buf, 69, valid_fields);
    _mav_put_uint8_t(buf, 70, fix_type);
    _mav_put_uint8_t(buf, 71, satellites_used);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN);
#else
    mavlink_hpt_gnss_fix_t packet;
    packet.time_us = time_us;
    packet.position_latitude_deg = position_latitude_deg;
    packet.position_longitude_deg = position_longitude_deg;
    packet.boot_id = boot_id;
    packet.position_height_ellipsoid_m = position_height_ellipsoid_m;
    packet.velocity_enu_east_mps = velocity_enu_east_mps;
    packet.velocity_enu_north_mps = velocity_enu_north_mps;
    packet.velocity_enu_up_mps = velocity_enu_up_mps;
    packet.position_std_enu_m_x = position_std_enu_m_x;
    packet.position_std_enu_m_y = position_std_enu_m_y;
    packet.position_std_enu_m_z = position_std_enu_m_z;
    packet.velocity_std_enu_mps_x = velocity_std_enu_mps_x;
    packet.velocity_std_enu_mps_y = velocity_std_enu_mps_y;
    packet.velocity_std_enu_mps_z = velocity_std_enu_mps_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.fix_type = fix_type;
    packet.satellites_used = satellites_used;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_GNSS_FIX;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_HPT_GNSS_FIX_MIN_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_CRC);
}

/**
 * @brief Pack a hpt_gnss_fix message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] GNSS solution epoch mapped to the boot clock.
 * @param sensor_id  Physical sensor.
 * @param valid_fields  GnssFix::ValidField bits.
 * @param fix_type  Fix quality.
 * @param satellites_used  Satellites used in the solution.
 * @param position_latitude_deg [deg] WGS84 latitude.
 * @param position_longitude_deg [deg] WGS84 longitude.
 * @param position_height_ellipsoid_m [m] WGS84 ellipsoid height.
 * @param velocity_enu_east_mps [m/s] ENU velocity, east.
 * @param velocity_enu_north_mps [m/s] ENU velocity, north.
 * @param velocity_enu_up_mps [m/s] ENU velocity, up.
 * @param position_std_enu_m_x [m] Position std dev, east.
 * @param position_std_enu_m_y [m] Position std dev, north.
 * @param position_std_enu_m_z [m] Position std dev, up (ignore without valid Height).
 * @param velocity_std_enu_mps_x [m/s] Velocity std dev, east.
 * @param velocity_std_enu_mps_y [m/s] Velocity std dev, north.
 * @param velocity_std_enu_mps_z [m/s] Velocity std dev, up.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_gnss_fix_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, uint8_t fix_type, uint8_t satellites_used, double position_latitude_deg, double position_longitude_deg, float position_height_ellipsoid_m, float velocity_enu_east_mps, float velocity_enu_north_mps, float velocity_enu_up_mps, float position_std_enu_m_x, float position_std_enu_m_y, float position_std_enu_m_z, float velocity_std_enu_mps_x, float velocity_std_enu_mps_y, float velocity_std_enu_mps_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_double(buf, 8, position_latitude_deg);
    _mav_put_double(buf, 16, position_longitude_deg);
    _mav_put_uint32_t(buf, 24, boot_id);
    _mav_put_float(buf, 28, position_height_ellipsoid_m);
    _mav_put_float(buf, 32, velocity_enu_east_mps);
    _mav_put_float(buf, 36, velocity_enu_north_mps);
    _mav_put_float(buf, 40, velocity_enu_up_mps);
    _mav_put_float(buf, 44, position_std_enu_m_x);
    _mav_put_float(buf, 48, position_std_enu_m_y);
    _mav_put_float(buf, 52, position_std_enu_m_z);
    _mav_put_float(buf, 56, velocity_std_enu_mps_x);
    _mav_put_float(buf, 60, velocity_std_enu_mps_y);
    _mav_put_float(buf, 64, velocity_std_enu_mps_z);
    _mav_put_uint8_t(buf, 68, sensor_id);
    _mav_put_uint8_t(buf, 69, valid_fields);
    _mav_put_uint8_t(buf, 70, fix_type);
    _mav_put_uint8_t(buf, 71, satellites_used);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN);
#else
    mavlink_hpt_gnss_fix_t packet;
    packet.time_us = time_us;
    packet.position_latitude_deg = position_latitude_deg;
    packet.position_longitude_deg = position_longitude_deg;
    packet.boot_id = boot_id;
    packet.position_height_ellipsoid_m = position_height_ellipsoid_m;
    packet.velocity_enu_east_mps = velocity_enu_east_mps;
    packet.velocity_enu_north_mps = velocity_enu_north_mps;
    packet.velocity_enu_up_mps = velocity_enu_up_mps;
    packet.position_std_enu_m_x = position_std_enu_m_x;
    packet.position_std_enu_m_y = position_std_enu_m_y;
    packet.position_std_enu_m_z = position_std_enu_m_z;
    packet.velocity_std_enu_mps_x = velocity_std_enu_mps_x;
    packet.velocity_std_enu_mps_y = velocity_std_enu_mps_y;
    packet.velocity_std_enu_mps_z = velocity_std_enu_mps_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.fix_type = fix_type;
    packet.satellites_used = satellites_used;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_GNSS_FIX;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_GNSS_FIX_MIN_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_HPT_GNSS_FIX_MIN_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN);
#endif
}

/**
 * @brief Pack a hpt_gnss_fix message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] GNSS solution epoch mapped to the boot clock.
 * @param sensor_id  Physical sensor.
 * @param valid_fields  GnssFix::ValidField bits.
 * @param fix_type  Fix quality.
 * @param satellites_used  Satellites used in the solution.
 * @param position_latitude_deg [deg] WGS84 latitude.
 * @param position_longitude_deg [deg] WGS84 longitude.
 * @param position_height_ellipsoid_m [m] WGS84 ellipsoid height.
 * @param velocity_enu_east_mps [m/s] ENU velocity, east.
 * @param velocity_enu_north_mps [m/s] ENU velocity, north.
 * @param velocity_enu_up_mps [m/s] ENU velocity, up.
 * @param position_std_enu_m_x [m] Position std dev, east.
 * @param position_std_enu_m_y [m] Position std dev, north.
 * @param position_std_enu_m_z [m] Position std dev, up (ignore without valid Height).
 * @param velocity_std_enu_mps_x [m/s] Velocity std dev, east.
 * @param velocity_std_enu_mps_y [m/s] Velocity std dev, north.
 * @param velocity_std_enu_mps_z [m/s] Velocity std dev, up.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hpt_gnss_fix_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t boot_id,uint64_t time_us,uint8_t sensor_id,uint8_t valid_fields,uint8_t fix_type,uint8_t satellites_used,double position_latitude_deg,double position_longitude_deg,float position_height_ellipsoid_m,float velocity_enu_east_mps,float velocity_enu_north_mps,float velocity_enu_up_mps,float position_std_enu_m_x,float position_std_enu_m_y,float position_std_enu_m_z,float velocity_std_enu_mps_x,float velocity_std_enu_mps_y,float velocity_std_enu_mps_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_double(buf, 8, position_latitude_deg);
    _mav_put_double(buf, 16, position_longitude_deg);
    _mav_put_uint32_t(buf, 24, boot_id);
    _mav_put_float(buf, 28, position_height_ellipsoid_m);
    _mav_put_float(buf, 32, velocity_enu_east_mps);
    _mav_put_float(buf, 36, velocity_enu_north_mps);
    _mav_put_float(buf, 40, velocity_enu_up_mps);
    _mav_put_float(buf, 44, position_std_enu_m_x);
    _mav_put_float(buf, 48, position_std_enu_m_y);
    _mav_put_float(buf, 52, position_std_enu_m_z);
    _mav_put_float(buf, 56, velocity_std_enu_mps_x);
    _mav_put_float(buf, 60, velocity_std_enu_mps_y);
    _mav_put_float(buf, 64, velocity_std_enu_mps_z);
    _mav_put_uint8_t(buf, 68, sensor_id);
    _mav_put_uint8_t(buf, 69, valid_fields);
    _mav_put_uint8_t(buf, 70, fix_type);
    _mav_put_uint8_t(buf, 71, satellites_used);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN);
#else
    mavlink_hpt_gnss_fix_t packet;
    packet.time_us = time_us;
    packet.position_latitude_deg = position_latitude_deg;
    packet.position_longitude_deg = position_longitude_deg;
    packet.boot_id = boot_id;
    packet.position_height_ellipsoid_m = position_height_ellipsoid_m;
    packet.velocity_enu_east_mps = velocity_enu_east_mps;
    packet.velocity_enu_north_mps = velocity_enu_north_mps;
    packet.velocity_enu_up_mps = velocity_enu_up_mps;
    packet.position_std_enu_m_x = position_std_enu_m_x;
    packet.position_std_enu_m_y = position_std_enu_m_y;
    packet.position_std_enu_m_z = position_std_enu_m_z;
    packet.velocity_std_enu_mps_x = velocity_std_enu_mps_x;
    packet.velocity_std_enu_mps_y = velocity_std_enu_mps_y;
    packet.velocity_std_enu_mps_z = velocity_std_enu_mps_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.fix_type = fix_type;
    packet.satellites_used = satellites_used;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HPT_GNSS_FIX;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_HPT_GNSS_FIX_MIN_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_CRC);
}

/**
 * @brief Encode a hpt_gnss_fix struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param hpt_gnss_fix C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_gnss_fix_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_hpt_gnss_fix_t* hpt_gnss_fix)
{
    return mavlink_msg_hpt_gnss_fix_pack(system_id, component_id, msg, hpt_gnss_fix->boot_id, hpt_gnss_fix->time_us, hpt_gnss_fix->sensor_id, hpt_gnss_fix->valid_fields, hpt_gnss_fix->fix_type, hpt_gnss_fix->satellites_used, hpt_gnss_fix->position_latitude_deg, hpt_gnss_fix->position_longitude_deg, hpt_gnss_fix->position_height_ellipsoid_m, hpt_gnss_fix->velocity_enu_east_mps, hpt_gnss_fix->velocity_enu_north_mps, hpt_gnss_fix->velocity_enu_up_mps, hpt_gnss_fix->position_std_enu_m_x, hpt_gnss_fix->position_std_enu_m_y, hpt_gnss_fix->position_std_enu_m_z, hpt_gnss_fix->velocity_std_enu_mps_x, hpt_gnss_fix->velocity_std_enu_mps_y, hpt_gnss_fix->velocity_std_enu_mps_z);
}

/**
 * @brief Encode a hpt_gnss_fix struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param hpt_gnss_fix C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_gnss_fix_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_hpt_gnss_fix_t* hpt_gnss_fix)
{
    return mavlink_msg_hpt_gnss_fix_pack_chan(system_id, component_id, chan, msg, hpt_gnss_fix->boot_id, hpt_gnss_fix->time_us, hpt_gnss_fix->sensor_id, hpt_gnss_fix->valid_fields, hpt_gnss_fix->fix_type, hpt_gnss_fix->satellites_used, hpt_gnss_fix->position_latitude_deg, hpt_gnss_fix->position_longitude_deg, hpt_gnss_fix->position_height_ellipsoid_m, hpt_gnss_fix->velocity_enu_east_mps, hpt_gnss_fix->velocity_enu_north_mps, hpt_gnss_fix->velocity_enu_up_mps, hpt_gnss_fix->position_std_enu_m_x, hpt_gnss_fix->position_std_enu_m_y, hpt_gnss_fix->position_std_enu_m_z, hpt_gnss_fix->velocity_std_enu_mps_x, hpt_gnss_fix->velocity_std_enu_mps_y, hpt_gnss_fix->velocity_std_enu_mps_z);
}

/**
 * @brief Encode a hpt_gnss_fix struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param hpt_gnss_fix C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hpt_gnss_fix_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_hpt_gnss_fix_t* hpt_gnss_fix)
{
    return mavlink_msg_hpt_gnss_fix_pack_status(system_id, component_id, _status, msg,  hpt_gnss_fix->boot_id, hpt_gnss_fix->time_us, hpt_gnss_fix->sensor_id, hpt_gnss_fix->valid_fields, hpt_gnss_fix->fix_type, hpt_gnss_fix->satellites_used, hpt_gnss_fix->position_latitude_deg, hpt_gnss_fix->position_longitude_deg, hpt_gnss_fix->position_height_ellipsoid_m, hpt_gnss_fix->velocity_enu_east_mps, hpt_gnss_fix->velocity_enu_north_mps, hpt_gnss_fix->velocity_enu_up_mps, hpt_gnss_fix->position_std_enu_m_x, hpt_gnss_fix->position_std_enu_m_y, hpt_gnss_fix->position_std_enu_m_z, hpt_gnss_fix->velocity_std_enu_mps_x, hpt_gnss_fix->velocity_std_enu_mps_y, hpt_gnss_fix->velocity_std_enu_mps_z);
}

/**
 * @brief Send a hpt_gnss_fix message
 * @param chan MAVLink channel to send the message
 *
 * @param boot_id  Changes on every flight-computer boot.
 * @param time_us [us] GNSS solution epoch mapped to the boot clock.
 * @param sensor_id  Physical sensor.
 * @param valid_fields  GnssFix::ValidField bits.
 * @param fix_type  Fix quality.
 * @param satellites_used  Satellites used in the solution.
 * @param position_latitude_deg [deg] WGS84 latitude.
 * @param position_longitude_deg [deg] WGS84 longitude.
 * @param position_height_ellipsoid_m [m] WGS84 ellipsoid height.
 * @param velocity_enu_east_mps [m/s] ENU velocity, east.
 * @param velocity_enu_north_mps [m/s] ENU velocity, north.
 * @param velocity_enu_up_mps [m/s] ENU velocity, up.
 * @param position_std_enu_m_x [m] Position std dev, east.
 * @param position_std_enu_m_y [m] Position std dev, north.
 * @param position_std_enu_m_z [m] Position std dev, up (ignore without valid Height).
 * @param velocity_std_enu_mps_x [m/s] Velocity std dev, east.
 * @param velocity_std_enu_mps_y [m/s] Velocity std dev, north.
 * @param velocity_std_enu_mps_z [m/s] Velocity std dev, up.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_hpt_gnss_fix_send(mavlink_channel_t chan, uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, uint8_t fix_type, uint8_t satellites_used, double position_latitude_deg, double position_longitude_deg, float position_height_ellipsoid_m, float velocity_enu_east_mps, float velocity_enu_north_mps, float velocity_enu_up_mps, float position_std_enu_m_x, float position_std_enu_m_y, float position_std_enu_m_z, float velocity_std_enu_mps_x, float velocity_std_enu_mps_y, float velocity_std_enu_mps_z)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN];
    _mav_put_uint64_t(buf, 0, time_us);
    _mav_put_double(buf, 8, position_latitude_deg);
    _mav_put_double(buf, 16, position_longitude_deg);
    _mav_put_uint32_t(buf, 24, boot_id);
    _mav_put_float(buf, 28, position_height_ellipsoid_m);
    _mav_put_float(buf, 32, velocity_enu_east_mps);
    _mav_put_float(buf, 36, velocity_enu_north_mps);
    _mav_put_float(buf, 40, velocity_enu_up_mps);
    _mav_put_float(buf, 44, position_std_enu_m_x);
    _mav_put_float(buf, 48, position_std_enu_m_y);
    _mav_put_float(buf, 52, position_std_enu_m_z);
    _mav_put_float(buf, 56, velocity_std_enu_mps_x);
    _mav_put_float(buf, 60, velocity_std_enu_mps_y);
    _mav_put_float(buf, 64, velocity_std_enu_mps_z);
    _mav_put_uint8_t(buf, 68, sensor_id);
    _mav_put_uint8_t(buf, 69, valid_fields);
    _mav_put_uint8_t(buf, 70, fix_type);
    _mav_put_uint8_t(buf, 71, satellites_used);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_GNSS_FIX, buf, MAVLINK_MSG_ID_HPT_GNSS_FIX_MIN_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_CRC);
#else
    mavlink_hpt_gnss_fix_t packet;
    packet.time_us = time_us;
    packet.position_latitude_deg = position_latitude_deg;
    packet.position_longitude_deg = position_longitude_deg;
    packet.boot_id = boot_id;
    packet.position_height_ellipsoid_m = position_height_ellipsoid_m;
    packet.velocity_enu_east_mps = velocity_enu_east_mps;
    packet.velocity_enu_north_mps = velocity_enu_north_mps;
    packet.velocity_enu_up_mps = velocity_enu_up_mps;
    packet.position_std_enu_m_x = position_std_enu_m_x;
    packet.position_std_enu_m_y = position_std_enu_m_y;
    packet.position_std_enu_m_z = position_std_enu_m_z;
    packet.velocity_std_enu_mps_x = velocity_std_enu_mps_x;
    packet.velocity_std_enu_mps_y = velocity_std_enu_mps_y;
    packet.velocity_std_enu_mps_z = velocity_std_enu_mps_z;
    packet.sensor_id = sensor_id;
    packet.valid_fields = valid_fields;
    packet.fix_type = fix_type;
    packet.satellites_used = satellites_used;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_GNSS_FIX, (const char *)&packet, MAVLINK_MSG_ID_HPT_GNSS_FIX_MIN_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_CRC);
#endif
}

/**
 * @brief Send a hpt_gnss_fix message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_hpt_gnss_fix_send_struct(mavlink_channel_t chan, const mavlink_hpt_gnss_fix_t* hpt_gnss_fix)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_hpt_gnss_fix_send(chan, hpt_gnss_fix->boot_id, hpt_gnss_fix->time_us, hpt_gnss_fix->sensor_id, hpt_gnss_fix->valid_fields, hpt_gnss_fix->fix_type, hpt_gnss_fix->satellites_used, hpt_gnss_fix->position_latitude_deg, hpt_gnss_fix->position_longitude_deg, hpt_gnss_fix->position_height_ellipsoid_m, hpt_gnss_fix->velocity_enu_east_mps, hpt_gnss_fix->velocity_enu_north_mps, hpt_gnss_fix->velocity_enu_up_mps, hpt_gnss_fix->position_std_enu_m_x, hpt_gnss_fix->position_std_enu_m_y, hpt_gnss_fix->position_std_enu_m_z, hpt_gnss_fix->velocity_std_enu_mps_x, hpt_gnss_fix->velocity_std_enu_mps_y, hpt_gnss_fix->velocity_std_enu_mps_z);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_GNSS_FIX, (const char *)hpt_gnss_fix, MAVLINK_MSG_ID_HPT_GNSS_FIX_MIN_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_CRC);
#endif
}

#if MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_hpt_gnss_fix_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t boot_id, uint64_t time_us, uint8_t sensor_id, uint8_t valid_fields, uint8_t fix_type, uint8_t satellites_used, double position_latitude_deg, double position_longitude_deg, float position_height_ellipsoid_m, float velocity_enu_east_mps, float velocity_enu_north_mps, float velocity_enu_up_mps, float position_std_enu_m_x, float position_std_enu_m_y, float position_std_enu_m_z, float velocity_std_enu_mps_x, float velocity_std_enu_mps_y, float velocity_std_enu_mps_z)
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
    _mav_put_float(buf, 44, position_std_enu_m_x);
    _mav_put_float(buf, 48, position_std_enu_m_y);
    _mav_put_float(buf, 52, position_std_enu_m_z);
    _mav_put_float(buf, 56, velocity_std_enu_mps_x);
    _mav_put_float(buf, 60, velocity_std_enu_mps_y);
    _mav_put_float(buf, 64, velocity_std_enu_mps_z);
    _mav_put_uint8_t(buf, 68, sensor_id);
    _mav_put_uint8_t(buf, 69, valid_fields);
    _mav_put_uint8_t(buf, 70, fix_type);
    _mav_put_uint8_t(buf, 71, satellites_used);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_GNSS_FIX, buf, MAVLINK_MSG_ID_HPT_GNSS_FIX_MIN_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_CRC);
#else
    mavlink_hpt_gnss_fix_t *packet = (mavlink_hpt_gnss_fix_t *)msgbuf;
    packet->time_us = time_us;
    packet->position_latitude_deg = position_latitude_deg;
    packet->position_longitude_deg = position_longitude_deg;
    packet->boot_id = boot_id;
    packet->position_height_ellipsoid_m = position_height_ellipsoid_m;
    packet->velocity_enu_east_mps = velocity_enu_east_mps;
    packet->velocity_enu_north_mps = velocity_enu_north_mps;
    packet->velocity_enu_up_mps = velocity_enu_up_mps;
    packet->position_std_enu_m_x = position_std_enu_m_x;
    packet->position_std_enu_m_y = position_std_enu_m_y;
    packet->position_std_enu_m_z = position_std_enu_m_z;
    packet->velocity_std_enu_mps_x = velocity_std_enu_mps_x;
    packet->velocity_std_enu_mps_y = velocity_std_enu_mps_y;
    packet->velocity_std_enu_mps_z = velocity_std_enu_mps_z;
    packet->sensor_id = sensor_id;
    packet->valid_fields = valid_fields;
    packet->fix_type = fix_type;
    packet->satellites_used = satellites_used;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HPT_GNSS_FIX, (const char *)packet, MAVLINK_MSG_ID_HPT_GNSS_FIX_MIN_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN, MAVLINK_MSG_ID_HPT_GNSS_FIX_CRC);
#endif
}
#endif

#endif

// MESSAGE HPT_GNSS_FIX UNPACKING


/**
 * @brief Get field boot_id from hpt_gnss_fix message
 *
 * @return  Changes on every flight-computer boot.
 */
static inline uint32_t mavlink_msg_hpt_gnss_fix_get_boot_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  24);
}

/**
 * @brief Get field time_us from hpt_gnss_fix message
 *
 * @return [us] GNSS solution epoch mapped to the boot clock.
 */
static inline uint64_t mavlink_msg_hpt_gnss_fix_get_time_us(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  0);
}

/**
 * @brief Get field sensor_id from hpt_gnss_fix message
 *
 * @return  Physical sensor.
 */
static inline uint8_t mavlink_msg_hpt_gnss_fix_get_sensor_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  68);
}

/**
 * @brief Get field valid_fields from hpt_gnss_fix message
 *
 * @return  GnssFix::ValidField bits.
 */
static inline uint8_t mavlink_msg_hpt_gnss_fix_get_valid_fields(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  69);
}

/**
 * @brief Get field fix_type from hpt_gnss_fix message
 *
 * @return  Fix quality.
 */
static inline uint8_t mavlink_msg_hpt_gnss_fix_get_fix_type(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  70);
}

/**
 * @brief Get field satellites_used from hpt_gnss_fix message
 *
 * @return  Satellites used in the solution.
 */
static inline uint8_t mavlink_msg_hpt_gnss_fix_get_satellites_used(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  71);
}

/**
 * @brief Get field position_latitude_deg from hpt_gnss_fix message
 *
 * @return [deg] WGS84 latitude.
 */
static inline double mavlink_msg_hpt_gnss_fix_get_position_latitude_deg(const mavlink_message_t* msg)
{
    return _MAV_RETURN_double(msg,  8);
}

/**
 * @brief Get field position_longitude_deg from hpt_gnss_fix message
 *
 * @return [deg] WGS84 longitude.
 */
static inline double mavlink_msg_hpt_gnss_fix_get_position_longitude_deg(const mavlink_message_t* msg)
{
    return _MAV_RETURN_double(msg,  16);
}

/**
 * @brief Get field position_height_ellipsoid_m from hpt_gnss_fix message
 *
 * @return [m] WGS84 ellipsoid height.
 */
static inline float mavlink_msg_hpt_gnss_fix_get_position_height_ellipsoid_m(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  28);
}

/**
 * @brief Get field velocity_enu_east_mps from hpt_gnss_fix message
 *
 * @return [m/s] ENU velocity, east.
 */
static inline float mavlink_msg_hpt_gnss_fix_get_velocity_enu_east_mps(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  32);
}

/**
 * @brief Get field velocity_enu_north_mps from hpt_gnss_fix message
 *
 * @return [m/s] ENU velocity, north.
 */
static inline float mavlink_msg_hpt_gnss_fix_get_velocity_enu_north_mps(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  36);
}

/**
 * @brief Get field velocity_enu_up_mps from hpt_gnss_fix message
 *
 * @return [m/s] ENU velocity, up.
 */
static inline float mavlink_msg_hpt_gnss_fix_get_velocity_enu_up_mps(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  40);
}

/**
 * @brief Get field position_std_enu_m_x from hpt_gnss_fix message
 *
 * @return [m] Position std dev, east.
 */
static inline float mavlink_msg_hpt_gnss_fix_get_position_std_enu_m_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  44);
}

/**
 * @brief Get field position_std_enu_m_y from hpt_gnss_fix message
 *
 * @return [m] Position std dev, north.
 */
static inline float mavlink_msg_hpt_gnss_fix_get_position_std_enu_m_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  48);
}

/**
 * @brief Get field position_std_enu_m_z from hpt_gnss_fix message
 *
 * @return [m] Position std dev, up (ignore without valid Height).
 */
static inline float mavlink_msg_hpt_gnss_fix_get_position_std_enu_m_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  52);
}

/**
 * @brief Get field velocity_std_enu_mps_x from hpt_gnss_fix message
 *
 * @return [m/s] Velocity std dev, east.
 */
static inline float mavlink_msg_hpt_gnss_fix_get_velocity_std_enu_mps_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  56);
}

/**
 * @brief Get field velocity_std_enu_mps_y from hpt_gnss_fix message
 *
 * @return [m/s] Velocity std dev, north.
 */
static inline float mavlink_msg_hpt_gnss_fix_get_velocity_std_enu_mps_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  60);
}

/**
 * @brief Get field velocity_std_enu_mps_z from hpt_gnss_fix message
 *
 * @return [m/s] Velocity std dev, up.
 */
static inline float mavlink_msg_hpt_gnss_fix_get_velocity_std_enu_mps_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  64);
}

/**
 * @brief Decode a hpt_gnss_fix message into a struct
 *
 * @param msg The message to decode
 * @param hpt_gnss_fix C-struct to decode the message contents into
 */
static inline void mavlink_msg_hpt_gnss_fix_decode(const mavlink_message_t* msg, mavlink_hpt_gnss_fix_t* hpt_gnss_fix)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    hpt_gnss_fix->time_us = mavlink_msg_hpt_gnss_fix_get_time_us(msg);
    hpt_gnss_fix->position_latitude_deg = mavlink_msg_hpt_gnss_fix_get_position_latitude_deg(msg);
    hpt_gnss_fix->position_longitude_deg = mavlink_msg_hpt_gnss_fix_get_position_longitude_deg(msg);
    hpt_gnss_fix->boot_id = mavlink_msg_hpt_gnss_fix_get_boot_id(msg);
    hpt_gnss_fix->position_height_ellipsoid_m = mavlink_msg_hpt_gnss_fix_get_position_height_ellipsoid_m(msg);
    hpt_gnss_fix->velocity_enu_east_mps = mavlink_msg_hpt_gnss_fix_get_velocity_enu_east_mps(msg);
    hpt_gnss_fix->velocity_enu_north_mps = mavlink_msg_hpt_gnss_fix_get_velocity_enu_north_mps(msg);
    hpt_gnss_fix->velocity_enu_up_mps = mavlink_msg_hpt_gnss_fix_get_velocity_enu_up_mps(msg);
    hpt_gnss_fix->position_std_enu_m_x = mavlink_msg_hpt_gnss_fix_get_position_std_enu_m_x(msg);
    hpt_gnss_fix->position_std_enu_m_y = mavlink_msg_hpt_gnss_fix_get_position_std_enu_m_y(msg);
    hpt_gnss_fix->position_std_enu_m_z = mavlink_msg_hpt_gnss_fix_get_position_std_enu_m_z(msg);
    hpt_gnss_fix->velocity_std_enu_mps_x = mavlink_msg_hpt_gnss_fix_get_velocity_std_enu_mps_x(msg);
    hpt_gnss_fix->velocity_std_enu_mps_y = mavlink_msg_hpt_gnss_fix_get_velocity_std_enu_mps_y(msg);
    hpt_gnss_fix->velocity_std_enu_mps_z = mavlink_msg_hpt_gnss_fix_get_velocity_std_enu_mps_z(msg);
    hpt_gnss_fix->sensor_id = mavlink_msg_hpt_gnss_fix_get_sensor_id(msg);
    hpt_gnss_fix->valid_fields = mavlink_msg_hpt_gnss_fix_get_valid_fields(msg);
    hpt_gnss_fix->fix_type = mavlink_msg_hpt_gnss_fix_get_fix_type(msg);
    hpt_gnss_fix->satellites_used = mavlink_msg_hpt_gnss_fix_get_satellites_used(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN? msg->len : MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN;
        memset(hpt_gnss_fix, 0, MAVLINK_MSG_ID_HPT_GNSS_FIX_LEN);
    memcpy(hpt_gnss_fix, _MAV_PAYLOAD(msg), len);
#endif
}
