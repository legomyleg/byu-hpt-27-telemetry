/** @file
 *    @brief MAVLink comm protocol testsuite generated from hpt.xml
 *    @see https://mavlink.io/en/
 */
#pragma once
#ifndef HPT_TESTSUITE_H
#define HPT_TESTSUITE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef MAVLINK_TEST_ALL
#define MAVLINK_TEST_ALL
static void mavlink_test_common(uint8_t, uint8_t, mavlink_message_t *last_msg);
static void mavlink_test_hpt(uint8_t, uint8_t, mavlink_message_t *last_msg);

static void mavlink_test_all(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
    mavlink_test_common(system_id, component_id, last_msg);
    mavlink_test_hpt(system_id, component_id, last_msg);
}
#endif

#include "../common/testsuite.h"


static void mavlink_test_hpt_estimated_state(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_HPT_ESTIMATED_STATE >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_hpt_estimated_state_t packet_in = {
        93372036854775807ULL,179.0,235.0,963498712,213.0,241.0,269.0,297.0,325.0,353.0,381.0,409.0,437.0,465.0,493.0,221,32
    };
    mavlink_hpt_estimated_state_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_us = packet_in.time_us;
        packet1.position_latitude_deg = packet_in.position_latitude_deg;
        packet1.position_longitude_deg = packet_in.position_longitude_deg;
        packet1.boot_id = packet_in.boot_id;
        packet1.position_height_ellipsoid_m = packet_in.position_height_ellipsoid_m;
        packet1.velocity_enu_east_mps = packet_in.velocity_enu_east_mps;
        packet1.velocity_enu_north_mps = packet_in.velocity_enu_north_mps;
        packet1.velocity_enu_up_mps = packet_in.velocity_enu_up_mps;
        packet1.attitude_body_to_enu_w = packet_in.attitude_body_to_enu_w;
        packet1.attitude_body_to_enu_x = packet_in.attitude_body_to_enu_x;
        packet1.attitude_body_to_enu_y = packet_in.attitude_body_to_enu_y;
        packet1.attitude_body_to_enu_z = packet_in.attitude_body_to_enu_z;
        packet1.angular_velocity_body_radps_x = packet_in.angular_velocity_body_radps_x;
        packet1.angular_velocity_body_radps_y = packet_in.angular_velocity_body_radps_y;
        packet1.angular_velocity_body_radps_z = packet_in.angular_velocity_body_radps_z;
        packet1.valid_fields = packet_in.valid_fields;
        packet1.status = packet_in.status;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_HPT_ESTIMATED_STATE_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_estimated_state_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_hpt_estimated_state_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_estimated_state_pack(system_id, component_id, &msg , packet1.boot_id , packet1.time_us , packet1.valid_fields , packet1.status , packet1.position_latitude_deg , packet1.position_longitude_deg , packet1.position_height_ellipsoid_m , packet1.velocity_enu_east_mps , packet1.velocity_enu_north_mps , packet1.velocity_enu_up_mps , packet1.attitude_body_to_enu_w , packet1.attitude_body_to_enu_x , packet1.attitude_body_to_enu_y , packet1.attitude_body_to_enu_z , packet1.angular_velocity_body_radps_x , packet1.angular_velocity_body_radps_y , packet1.angular_velocity_body_radps_z );
    mavlink_msg_hpt_estimated_state_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_estimated_state_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.boot_id , packet1.time_us , packet1.valid_fields , packet1.status , packet1.position_latitude_deg , packet1.position_longitude_deg , packet1.position_height_ellipsoid_m , packet1.velocity_enu_east_mps , packet1.velocity_enu_north_mps , packet1.velocity_enu_up_mps , packet1.attitude_body_to_enu_w , packet1.attitude_body_to_enu_x , packet1.attitude_body_to_enu_y , packet1.attitude_body_to_enu_z , packet1.angular_velocity_body_radps_x , packet1.angular_velocity_body_radps_y , packet1.angular_velocity_body_radps_z );
    mavlink_msg_hpt_estimated_state_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_hpt_estimated_state_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_estimated_state_send(MAVLINK_COMM_1 , packet1.boot_id , packet1.time_us , packet1.valid_fields , packet1.status , packet1.position_latitude_deg , packet1.position_longitude_deg , packet1.position_height_ellipsoid_m , packet1.velocity_enu_east_mps , packet1.velocity_enu_north_mps , packet1.velocity_enu_up_mps , packet1.attitude_body_to_enu_w , packet1.attitude_body_to_enu_x , packet1.attitude_body_to_enu_y , packet1.attitude_body_to_enu_z , packet1.angular_velocity_body_radps_x , packet1.angular_velocity_body_radps_y , packet1.angular_velocity_body_radps_z );
    mavlink_msg_hpt_estimated_state_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("HPT_ESTIMATED_STATE") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_HPT_ESTIMATED_STATE) != NULL);
#endif
}

static void mavlink_test_hpt_estimate_uncertainty(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_hpt_estimate_uncertainty_t packet_in = {
        93372036854775807ULL,963497880,101.0,129.0,157.0,185.0,213.0,241.0,269.0,297.0,325.0,149
    };
    mavlink_hpt_estimate_uncertainty_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_us = packet_in.time_us;
        packet1.boot_id = packet_in.boot_id;
        packet1.position_std_enu_m_x = packet_in.position_std_enu_m_x;
        packet1.position_std_enu_m_y = packet_in.position_std_enu_m_y;
        packet1.position_std_enu_m_z = packet_in.position_std_enu_m_z;
        packet1.velocity_std_enu_mps_x = packet_in.velocity_std_enu_mps_x;
        packet1.velocity_std_enu_mps_y = packet_in.velocity_std_enu_mps_y;
        packet1.velocity_std_enu_mps_z = packet_in.velocity_std_enu_mps_z;
        packet1.attitude_std_body_rad_x = packet_in.attitude_std_body_rad_x;
        packet1.attitude_std_body_rad_y = packet_in.attitude_std_body_rad_y;
        packet1.attitude_std_body_rad_z = packet_in.attitude_std_body_rad_z;
        packet1.valid_fields = packet_in.valid_fields;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_estimate_uncertainty_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_hpt_estimate_uncertainty_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_estimate_uncertainty_pack(system_id, component_id, &msg , packet1.boot_id , packet1.time_us , packet1.valid_fields , packet1.position_std_enu_m_x , packet1.position_std_enu_m_y , packet1.position_std_enu_m_z , packet1.velocity_std_enu_mps_x , packet1.velocity_std_enu_mps_y , packet1.velocity_std_enu_mps_z , packet1.attitude_std_body_rad_x , packet1.attitude_std_body_rad_y , packet1.attitude_std_body_rad_z );
    mavlink_msg_hpt_estimate_uncertainty_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_estimate_uncertainty_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.boot_id , packet1.time_us , packet1.valid_fields , packet1.position_std_enu_m_x , packet1.position_std_enu_m_y , packet1.position_std_enu_m_z , packet1.velocity_std_enu_mps_x , packet1.velocity_std_enu_mps_y , packet1.velocity_std_enu_mps_z , packet1.attitude_std_body_rad_x , packet1.attitude_std_body_rad_y , packet1.attitude_std_body_rad_z );
    mavlink_msg_hpt_estimate_uncertainty_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_hpt_estimate_uncertainty_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_estimate_uncertainty_send(MAVLINK_COMM_1 , packet1.boot_id , packet1.time_us , packet1.valid_fields , packet1.position_std_enu_m_x , packet1.position_std_enu_m_y , packet1.position_std_enu_m_z , packet1.velocity_std_enu_mps_x , packet1.velocity_std_enu_mps_y , packet1.velocity_std_enu_mps_z , packet1.attitude_std_body_rad_x , packet1.attitude_std_body_rad_y , packet1.attitude_std_body_rad_z );
    mavlink_msg_hpt_estimate_uncertainty_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("HPT_ESTIMATE_UNCERTAINTY") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY) != NULL);
#endif
}

static void mavlink_test_hpt_raw_inertial(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_HPT_RAW_INERTIAL >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_hpt_raw_inertial_t packet_in = {
        93372036854775807ULL,963497880,101.0,129.0,157.0,185.0,213.0,241.0,269.0,297.0,325.0,149,216,27,94,161,228
    };
    mavlink_hpt_raw_inertial_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_us = packet_in.time_us;
        packet1.boot_id = packet_in.boot_id;
        packet1.std_accel_mps2_x = packet_in.std_accel_mps2_x;
        packet1.std_accel_mps2_y = packet_in.std_accel_mps2_y;
        packet1.std_accel_mps2_z = packet_in.std_accel_mps2_z;
        packet1.high_g_accel_mps2_x = packet_in.high_g_accel_mps2_x;
        packet1.high_g_accel_mps2_y = packet_in.high_g_accel_mps2_y;
        packet1.high_g_accel_mps2_z = packet_in.high_g_accel_mps2_z;
        packet1.gyro_radps_x = packet_in.gyro_radps_x;
        packet1.gyro_radps_y = packet_in.gyro_radps_y;
        packet1.gyro_radps_z = packet_in.gyro_radps_z;
        packet1.sensor_id = packet_in.sensor_id;
        packet1.valid_fields = packet_in.valid_fields;
        packet1.std_accel_saturation_axes = packet_in.std_accel_saturation_axes;
        packet1.high_g_accel_saturation_axes = packet_in.high_g_accel_saturation_axes;
        packet1.gyro_saturation_axes = packet_in.gyro_saturation_axes;
        packet1.preferred_accelerometer = packet_in.preferred_accelerometer;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_HPT_RAW_INERTIAL_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_HPT_RAW_INERTIAL_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_raw_inertial_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_hpt_raw_inertial_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_raw_inertial_pack(system_id, component_id, &msg , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.std_accel_mps2_x , packet1.std_accel_mps2_y , packet1.std_accel_mps2_z , packet1.high_g_accel_mps2_x , packet1.high_g_accel_mps2_y , packet1.high_g_accel_mps2_z , packet1.gyro_radps_x , packet1.gyro_radps_y , packet1.gyro_radps_z , packet1.std_accel_saturation_axes , packet1.high_g_accel_saturation_axes , packet1.gyro_saturation_axes , packet1.preferred_accelerometer );
    mavlink_msg_hpt_raw_inertial_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_raw_inertial_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.std_accel_mps2_x , packet1.std_accel_mps2_y , packet1.std_accel_mps2_z , packet1.high_g_accel_mps2_x , packet1.high_g_accel_mps2_y , packet1.high_g_accel_mps2_z , packet1.gyro_radps_x , packet1.gyro_radps_y , packet1.gyro_radps_z , packet1.std_accel_saturation_axes , packet1.high_g_accel_saturation_axes , packet1.gyro_saturation_axes , packet1.preferred_accelerometer );
    mavlink_msg_hpt_raw_inertial_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_hpt_raw_inertial_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_raw_inertial_send(MAVLINK_COMM_1 , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.std_accel_mps2_x , packet1.std_accel_mps2_y , packet1.std_accel_mps2_z , packet1.high_g_accel_mps2_x , packet1.high_g_accel_mps2_y , packet1.high_g_accel_mps2_z , packet1.gyro_radps_x , packet1.gyro_radps_y , packet1.gyro_radps_z , packet1.std_accel_saturation_axes , packet1.high_g_accel_saturation_axes , packet1.gyro_saturation_axes , packet1.preferred_accelerometer );
    mavlink_msg_hpt_raw_inertial_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("HPT_RAW_INERTIAL") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_HPT_RAW_INERTIAL) != NULL);
#endif
}

static void mavlink_test_hpt_inertial(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_HPT_INERTIAL >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_hpt_inertial_t packet_in = {
        93372036854775807ULL,963497880,101.0,129.0,157.0,185.0,213.0,241.0,113,180,247,58
    };
    mavlink_hpt_inertial_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_us = packet_in.time_us;
        packet1.boot_id = packet_in.boot_id;
        packet1.specific_force_body_mps2_x = packet_in.specific_force_body_mps2_x;
        packet1.specific_force_body_mps2_y = packet_in.specific_force_body_mps2_y;
        packet1.specific_force_body_mps2_z = packet_in.specific_force_body_mps2_z;
        packet1.angular_rate_radps_x = packet_in.angular_rate_radps_x;
        packet1.angular_rate_radps_y = packet_in.angular_rate_radps_y;
        packet1.angular_rate_radps_z = packet_in.angular_rate_radps_z;
        packet1.sensor_id = packet_in.sensor_id;
        packet1.valid_fields = packet_in.valid_fields;
        packet1.specific_force_saturation_axes = packet_in.specific_force_saturation_axes;
        packet1.angular_rate_saturation_axes = packet_in.angular_rate_saturation_axes;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_HPT_INERTIAL_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_HPT_INERTIAL_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_inertial_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_hpt_inertial_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_inertial_pack(system_id, component_id, &msg , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.specific_force_body_mps2_x , packet1.specific_force_body_mps2_y , packet1.specific_force_body_mps2_z , packet1.angular_rate_radps_x , packet1.angular_rate_radps_y , packet1.angular_rate_radps_z , packet1.specific_force_saturation_axes , packet1.angular_rate_saturation_axes );
    mavlink_msg_hpt_inertial_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_inertial_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.specific_force_body_mps2_x , packet1.specific_force_body_mps2_y , packet1.specific_force_body_mps2_z , packet1.angular_rate_radps_x , packet1.angular_rate_radps_y , packet1.angular_rate_radps_z , packet1.specific_force_saturation_axes , packet1.angular_rate_saturation_axes );
    mavlink_msg_hpt_inertial_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_hpt_inertial_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_inertial_send(MAVLINK_COMM_1 , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.specific_force_body_mps2_x , packet1.specific_force_body_mps2_y , packet1.specific_force_body_mps2_z , packet1.angular_rate_radps_x , packet1.angular_rate_radps_y , packet1.angular_rate_radps_z , packet1.specific_force_saturation_axes , packet1.angular_rate_saturation_axes );
    mavlink_msg_hpt_inertial_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("HPT_INERTIAL") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_HPT_INERTIAL) != NULL);
#endif
}

static void mavlink_test_hpt_barometer(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_HPT_BAROMETER >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_hpt_barometer_t packet_in = {
        93372036854775807ULL,963497880,101.0,129.0,65,132
    };
    mavlink_hpt_barometer_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_us = packet_in.time_us;
        packet1.boot_id = packet_in.boot_id;
        packet1.pressure_pa = packet_in.pressure_pa;
        packet1.temperature_c = packet_in.temperature_c;
        packet1.sensor_id = packet_in.sensor_id;
        packet1.valid_fields = packet_in.valid_fields;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_HPT_BAROMETER_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_HPT_BAROMETER_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_barometer_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_hpt_barometer_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_barometer_pack(system_id, component_id, &msg , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.pressure_pa , packet1.temperature_c );
    mavlink_msg_hpt_barometer_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_barometer_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.pressure_pa , packet1.temperature_c );
    mavlink_msg_hpt_barometer_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_hpt_barometer_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_barometer_send(MAVLINK_COMM_1 , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.pressure_pa , packet1.temperature_c );
    mavlink_msg_hpt_barometer_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("HPT_BAROMETER") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_HPT_BAROMETER) != NULL);
#endif
}

static void mavlink_test_hpt_magnetometer(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_HPT_MAGNETOMETER >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_hpt_magnetometer_t packet_in = {
        93372036854775807ULL,963497880,101.0,129.0,157.0,77,144,211
    };
    mavlink_hpt_magnetometer_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_us = packet_in.time_us;
        packet1.boot_id = packet_in.boot_id;
        packet1.magnetic_field_body_ut_x = packet_in.magnetic_field_body_ut_x;
        packet1.magnetic_field_body_ut_y = packet_in.magnetic_field_body_ut_y;
        packet1.magnetic_field_body_ut_z = packet_in.magnetic_field_body_ut_z;
        packet1.sensor_id = packet_in.sensor_id;
        packet1.valid_fields = packet_in.valid_fields;
        packet1.saturation_axes = packet_in.saturation_axes;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_HPT_MAGNETOMETER_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_HPT_MAGNETOMETER_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_magnetometer_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_hpt_magnetometer_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_magnetometer_pack(system_id, component_id, &msg , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.magnetic_field_body_ut_x , packet1.magnetic_field_body_ut_y , packet1.magnetic_field_body_ut_z , packet1.saturation_axes );
    mavlink_msg_hpt_magnetometer_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_magnetometer_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.magnetic_field_body_ut_x , packet1.magnetic_field_body_ut_y , packet1.magnetic_field_body_ut_z , packet1.saturation_axes );
    mavlink_msg_hpt_magnetometer_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_hpt_magnetometer_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_magnetometer_send(MAVLINK_COMM_1 , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.magnetic_field_body_ut_x , packet1.magnetic_field_body_ut_y , packet1.magnetic_field_body_ut_z , packet1.saturation_axes );
    mavlink_msg_hpt_magnetometer_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("HPT_MAGNETOMETER") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_HPT_MAGNETOMETER) != NULL);
#endif
}

static void mavlink_test_hpt_gnss_fix(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_HPT_GNSS_FIX >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_hpt_gnss_fix_t packet_in = {
        93372036854775807ULL,179.0,235.0,963498712,213.0,241.0,269.0,297.0,325.0,353.0,381.0,409.0,437.0,465.0,209,20,87,154
    };
    mavlink_hpt_gnss_fix_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_us = packet_in.time_us;
        packet1.position_latitude_deg = packet_in.position_latitude_deg;
        packet1.position_longitude_deg = packet_in.position_longitude_deg;
        packet1.boot_id = packet_in.boot_id;
        packet1.position_height_ellipsoid_m = packet_in.position_height_ellipsoid_m;
        packet1.velocity_enu_east_mps = packet_in.velocity_enu_east_mps;
        packet1.velocity_enu_north_mps = packet_in.velocity_enu_north_mps;
        packet1.velocity_enu_up_mps = packet_in.velocity_enu_up_mps;
        packet1.position_std_enu_m_x = packet_in.position_std_enu_m_x;
        packet1.position_std_enu_m_y = packet_in.position_std_enu_m_y;
        packet1.position_std_enu_m_z = packet_in.position_std_enu_m_z;
        packet1.velocity_std_enu_mps_x = packet_in.velocity_std_enu_mps_x;
        packet1.velocity_std_enu_mps_y = packet_in.velocity_std_enu_mps_y;
        packet1.velocity_std_enu_mps_z = packet_in.velocity_std_enu_mps_z;
        packet1.sensor_id = packet_in.sensor_id;
        packet1.valid_fields = packet_in.valid_fields;
        packet1.fix_type = packet_in.fix_type;
        packet1.satellites_used = packet_in.satellites_used;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_HPT_GNSS_FIX_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_HPT_GNSS_FIX_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_gnss_fix_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_hpt_gnss_fix_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_gnss_fix_pack(system_id, component_id, &msg , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.fix_type , packet1.satellites_used , packet1.position_latitude_deg , packet1.position_longitude_deg , packet1.position_height_ellipsoid_m , packet1.velocity_enu_east_mps , packet1.velocity_enu_north_mps , packet1.velocity_enu_up_mps , packet1.position_std_enu_m_x , packet1.position_std_enu_m_y , packet1.position_std_enu_m_z , packet1.velocity_std_enu_mps_x , packet1.velocity_std_enu_mps_y , packet1.velocity_std_enu_mps_z );
    mavlink_msg_hpt_gnss_fix_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_gnss_fix_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.fix_type , packet1.satellites_used , packet1.position_latitude_deg , packet1.position_longitude_deg , packet1.position_height_ellipsoid_m , packet1.velocity_enu_east_mps , packet1.velocity_enu_north_mps , packet1.velocity_enu_up_mps , packet1.position_std_enu_m_x , packet1.position_std_enu_m_y , packet1.position_std_enu_m_z , packet1.velocity_std_enu_mps_x , packet1.velocity_std_enu_mps_y , packet1.velocity_std_enu_mps_z );
    mavlink_msg_hpt_gnss_fix_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_hpt_gnss_fix_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_gnss_fix_send(MAVLINK_COMM_1 , packet1.boot_id , packet1.time_us , packet1.sensor_id , packet1.valid_fields , packet1.fix_type , packet1.satellites_used , packet1.position_latitude_deg , packet1.position_longitude_deg , packet1.position_height_ellipsoid_m , packet1.velocity_enu_east_mps , packet1.velocity_enu_north_mps , packet1.velocity_enu_up_mps , packet1.position_std_enu_m_x , packet1.position_std_enu_m_y , packet1.position_std_enu_m_z , packet1.velocity_std_enu_mps_x , packet1.velocity_std_enu_mps_y , packet1.velocity_std_enu_mps_z );
    mavlink_msg_hpt_gnss_fix_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("HPT_GNSS_FIX") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_HPT_GNSS_FIX) != NULL);
#endif
}

static void mavlink_test_hpt_system_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_HPT_SYSTEM_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_hpt_system_status_t packet_in = {
        93372036854775807ULL,963497880,101.0,129.0,963498504,77,144,211
    };
    mavlink_hpt_system_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_us = packet_in.time_us;
        packet1.boot_id = packet_in.boot_id;
        packet1.battery_voltage_v = packet_in.battery_voltage_v;
        packet1.board_temperature_c = packet_in.board_temperature_c;
        packet1.active_faults = packet_in.active_faults;
        packet1.valid_fields = packet_in.valid_fields;
        packet1.flight_phase = packet_in.flight_phase;
        packet1.logging_status = packet_in.logging_status;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_HPT_SYSTEM_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_system_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_hpt_system_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_system_status_pack(system_id, component_id, &msg , packet1.boot_id , packet1.time_us , packet1.valid_fields , packet1.flight_phase , packet1.logging_status , packet1.battery_voltage_v , packet1.board_temperature_c , packet1.active_faults );
    mavlink_msg_hpt_system_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_system_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.boot_id , packet1.time_us , packet1.valid_fields , packet1.flight_phase , packet1.logging_status , packet1.battery_voltage_v , packet1.board_temperature_c , packet1.active_faults );
    mavlink_msg_hpt_system_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_hpt_system_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_system_status_send(MAVLINK_COMM_1 , packet1.boot_id , packet1.time_us , packet1.valid_fields , packet1.flight_phase , packet1.logging_status , packet1.battery_voltage_v , packet1.board_temperature_c , packet1.active_faults );
    mavlink_msg_hpt_system_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("HPT_SYSTEM_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_HPT_SYSTEM_STATUS) != NULL);
#endif
}

static void mavlink_test_hpt_flight_event(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_HPT_FLIGHT_EVENT >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_hpt_flight_event_t packet_in = {
        93372036854775807ULL,963497880,963498088,963498296,65
    };
    mavlink_hpt_flight_event_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_us = packet_in.time_us;
        packet1.boot_id = packet_in.boot_id;
        packet1.event_id = packet_in.event_id;
        packet1.affected_faults = packet_in.affected_faults;
        packet1.event_type = packet_in.event_type;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_HPT_FLIGHT_EVENT_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_flight_event_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_hpt_flight_event_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_flight_event_pack(system_id, component_id, &msg , packet1.boot_id , packet1.time_us , packet1.event_id , packet1.event_type , packet1.affected_faults );
    mavlink_msg_hpt_flight_event_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_flight_event_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.boot_id , packet1.time_us , packet1.event_id , packet1.event_type , packet1.affected_faults );
    mavlink_msg_hpt_flight_event_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_hpt_flight_event_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_hpt_flight_event_send(MAVLINK_COMM_1 , packet1.boot_id , packet1.time_us , packet1.event_id , packet1.event_type , packet1.affected_faults );
    mavlink_msg_hpt_flight_event_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("HPT_FLIGHT_EVENT") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_HPT_FLIGHT_EVENT) != NULL);
#endif
}

static void mavlink_test_hpt(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
    mavlink_test_hpt_estimated_state(system_id, component_id, last_msg);
    mavlink_test_hpt_estimate_uncertainty(system_id, component_id, last_msg);
    mavlink_test_hpt_raw_inertial(system_id, component_id, last_msg);
    mavlink_test_hpt_inertial(system_id, component_id, last_msg);
    mavlink_test_hpt_barometer(system_id, component_id, last_msg);
    mavlink_test_hpt_magnetometer(system_id, component_id, last_msg);
    mavlink_test_hpt_gnss_fix(system_id, component_id, last_msg);
    mavlink_test_hpt_system_status(system_id, component_id, last_msg);
    mavlink_test_hpt_flight_event(system_id, component_id, last_msg);
}

#ifdef __cplusplus
}
#endif // __cplusplus
#endif // HPT_TESTSUITE_H
