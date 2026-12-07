#pragma once
// hpt/mavlink_pack.hpp
//
// One function per message: data-contract struct in, MAVLink message out.
//
// Why this file exists: the generated mavlink_msg_hpt_*_pack() functions take
// every field as a separate argument (up to 20 of them, in a fixed order).
// That's easy to get wrong, e.g. swapping two floats compiles fine but sends
// garbage. These wrappers do that long argument list once, carefully, so the
// rest of the code can just say `pack(sender, msg, barometer_sample)`.
//
// Used by the replay sender today, and meant to be reused by the STM32
// flight-computer firmware later (it's plain C++ with no OS dependencies).
//
// Each pack call also stamps the packet with a sequence number. The generated
// code keeps one counter per MAVLink "channel" (MAVLINK_COMM_0 here) and adds
// 1 to it for every packet. The ground uses gaps in that number to count
// lost packets.

#include <hpt/mavlink.h>
#include <hpt/telemetry.hpp>

#include <cstdint>

namespace hpt::telemetry {

// Who is sending. Every MAVLink packet carries these two IDs.
struct SenderId {
    std::uint8_t system_id = 1;     // which vehicle (our rocket)
    std::uint8_t component_id = 1;  // which part of it (the SRAD flight computer)
};

inline void pack(const SenderId& from, mavlink_message_t& msg, const BarometerSample& s) {
    mavlink_msg_hpt_barometer_pack(from.system_id, from.component_id, &msg,
                                   s.time.boot_id, s.time.time_us, s.sensor_id, s.valid_fields,
                                   s.pressure_pa, s.temperature_c);
}

inline void pack(const SenderId& from, mavlink_message_t& msg, const InertialMeasurement& s) {
    mavlink_msg_hpt_inertial_pack(from.system_id, from.component_id, &msg,
                                  s.time.boot_id, s.time.time_us, s.sensor_id, s.valid_fields,
                                  s.specific_force_body_mps2.x, s.specific_force_body_mps2.y,
                                  s.specific_force_body_mps2.z,
                                  s.angular_rate_radps.x, s.angular_rate_radps.y,
                                  s.angular_rate_radps.z,
                                  s.specific_force_saturation_axes, s.angular_rate_saturation_axes);
}

inline void pack(const SenderId& from, mavlink_message_t& msg, const RawInertialSample& s) {
    mavlink_msg_hpt_raw_inertial_pack(from.system_id, from.component_id, &msg,
                                      s.time.boot_id, s.time.time_us, s.sensor_id, s.valid_fields,
                                      s.std_accel_mps2.x, s.std_accel_mps2.y, s.std_accel_mps2.z,
                                      s.high_g_accel_mps2.x, s.high_g_accel_mps2.y,
                                      s.high_g_accel_mps2.z,
                                      s.gyro_radps.x, s.gyro_radps.y, s.gyro_radps.z,
                                      s.std_accel_saturation_axes, s.high_g_accel_saturation_axes,
                                      s.gyro_saturation_axes,
                                      static_cast<std::uint8_t>(s.preferred_accelerometer));
}

inline void pack(const SenderId& from, mavlink_message_t& msg, const MagnetometerSample& s) {
    mavlink_msg_hpt_magnetometer_pack(from.system_id, from.component_id, &msg,
                                      s.time.boot_id, s.time.time_us, s.sensor_id, s.valid_fields,
                                      s.magnetic_field_body_uT.x, s.magnetic_field_body_uT.y,
                                      s.magnetic_field_body_uT.z, s.saturation_axes);
}

inline void pack(const SenderId& from, mavlink_message_t& msg, const GnssFix& s) {
    mavlink_msg_hpt_gnss_fix_pack(from.system_id, from.component_id, &msg,
                                  s.time.boot_id, s.time.time_us, s.sensor_id, s.valid_fields,
                                  static_cast<std::uint8_t>(s.fix_type), s.satellites_used,
                                  s.position.latitude_deg, s.position.longitude_deg,
                                  s.position.height_ellipsoid_m,
                                  s.velocity_enu.east_mps, s.velocity_enu.north_mps,
                                  s.velocity_enu.up_mps,
                                  s.position_std_enu_m.x, s.position_std_enu_m.y,
                                  s.position_std_enu_m.z,
                                  s.velocity_std_enu_mps.x, s.velocity_std_enu_mps.y,
                                  s.velocity_std_enu_mps.z);
}

inline void pack(const SenderId& from, mavlink_message_t& msg, const SystemStatus& s) {
    mavlink_msg_hpt_system_status_pack(from.system_id, from.component_id, &msg,
                                       s.time.boot_id, s.time.time_us, s.valid_fields,
                                       static_cast<std::uint8_t>(s.flight_phase),
                                       static_cast<std::uint8_t>(s.logging_status),
                                       s.battery_voltage_v, s.board_temperature_c,
                                       s.active_faults);
}

inline void pack(const SenderId& from, mavlink_message_t& msg, const FlightEvent& s) {
    mavlink_msg_hpt_flight_event_pack(from.system_id, from.component_id, &msg,
                                      s.time.boot_id, s.time.time_us, s.event_id,
                                      static_cast<std::uint8_t>(s.event_type), s.affected_faults);
}

// EstimatedState is ONE struct but goes out as TWO messages (the data contract
// splits it because uncertainty doesn't need to update as often), so these
// two get their own names instead of overloading pack().

inline void pack_estimated_state(const SenderId& from, mavlink_message_t& msg,
                                 const EstimatedState& s) {
    mavlink_msg_hpt_estimated_state_pack(from.system_id, from.component_id, &msg,
                                         s.time.boot_id, s.time.time_us, s.valid_fields,
                                         static_cast<std::uint8_t>(s.status),
                                         s.position.latitude_deg, s.position.longitude_deg,
                                         s.position.height_ellipsoid_m,
                                         s.velocity_enu.east_mps, s.velocity_enu.north_mps,
                                         s.velocity_enu.up_mps,
                                         s.attitude_body_to_enu.w, s.attitude_body_to_enu.x,
                                         s.attitude_body_to_enu.y, s.attitude_body_to_enu.z,
                                         s.angular_velocity_body_radps.x,
                                         s.angular_velocity_body_radps.y,
                                         s.angular_velocity_body_radps.z);
}

inline void pack_estimate_uncertainty(const SenderId& from, mavlink_message_t& msg,
                                      const EstimatedState& s) {
    mavlink_msg_hpt_estimate_uncertainty_pack(from.system_id, from.component_id, &msg,
                                              s.time.boot_id, s.time.time_us, s.valid_fields,
                                              s.position_std_enu_m.x, s.position_std_enu_m.y,
                                              s.position_std_enu_m.z,
                                              s.velocity_std_enu_mps.x, s.velocity_std_enu_mps.y,
                                              s.velocity_std_enu_mps.z,
                                              s.attitude_std_body_rad.x, s.attitude_std_body_rad.y,
                                              s.attitude_std_body_rad.z);
}

// HEARTBEAT is MAVLink's standard "I'm alive" message (from minimal.xml).
inline void pack_heartbeat(const SenderId& from, mavlink_message_t& msg) {
    mavlink_msg_heartbeat_pack(from.system_id, from.component_id, &msg,
                               MAV_TYPE_ROCKET,        // what kind of vehicle
                               MAV_AUTOPILOT_INVALID,  // we're not a drone autopilot
                               0,                      // base_mode: unused by us
                               0,                      // custom_mode: unused by us
                               MAV_STATE_ACTIVE);
}

}  // namespace hpt::telemetry
