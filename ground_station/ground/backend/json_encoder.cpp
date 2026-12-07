#include "json_encoder.hpp"

#include <charconv>
#include <cmath>
#include <cstdlib>
#include <string>

namespace hpt::ground {

using namespace hpt::telemetry;

namespace {

// --- Small helpers -----------------------------------------------------------

// Converts a float for JSON without float->double noise.
//
// Why this is needed: 31.4 can't be stored exactly in binary. As a float it is
// really 31.3999996185..., and converting that to double (which JSON uses)
// would print "31.399999618530273". std::to_chars gives the SHORTEST text that
// still reads back as the same float ("31.4"), and we use that value instead.
Json f32(float v) {
    if (!std::isfinite(v)) return nullptr;  // JSON has no NaN/Infinity
    char buf[32];
    const auto result = std::to_chars(buf, buf + sizeof(buf), v);
    return std::strtod(std::string(buf, result.ptr).c_str(), nullptr);
}

// The heart of the null rule: the value if its valid bit is set, else null.
//   valid_fields & bit  -> nonzero (true) only if that bit is on.
Json if_valid(std::uint8_t valid_fields, std::uint8_t bit, Json value) {
    return (valid_fields & bit) ? std::move(value) : Json(nullptr);
}

// The six envelope keys every message starts with.
Json envelope(const char* type, std::uint32_t boot_id, std::uint64_t time_us,
              const GroundReceiveInfo& rx) {
    Json j;
    j["type"] = type;
    j["v"] = 1;
    j["boot_id"] = boot_id;
    j["time_us"] = time_us;
    j["link_seq"] = rx.link_seq;  // real link, so never null here
    j["ground_rx_unix_us"] = rx.ground_rx_unix_us;
    return j;
}

// --- One function per message type ---------------------------------------
// Each one: decode the MAVLink payload into the generated C struct, then copy
// fields into JSON, applying the valid-bit rule.

Json estimated_state(const mavlink_message_t& msg, const GroundReceiveInfo& rx) {
    mavlink_hpt_estimated_state_t m{};
    mavlink_msg_hpt_estimated_state_decode(&msg, &m);
    const std::uint8_t vf = m.valid_fields;

    Json j = envelope("ESTIMATED_STATE", m.boot_id, m.time_us, rx);
    j["valid_fields"] = vf;
    j["status"] = m.status;
    j["position_latitude_deg"] = if_valid(vf, EstimatedState::Position, m.position_latitude_deg);
    j["position_longitude_deg"] = if_valid(vf, EstimatedState::Position, m.position_longitude_deg);
    j["position_height_ellipsoid_m"] =
        if_valid(vf, EstimatedState::Position, f32(m.position_height_ellipsoid_m));
    j["velocity_enu_east_mps"] = if_valid(vf, EstimatedState::Velocity, f32(m.velocity_enu_east_mps));
    j["velocity_enu_north_mps"] = if_valid(vf, EstimatedState::Velocity, f32(m.velocity_enu_north_mps));
    j["velocity_enu_up_mps"] = if_valid(vf, EstimatedState::Velocity, f32(m.velocity_enu_up_mps));
    j["attitude_body_to_enu_w"] = if_valid(vf, EstimatedState::Attitude, f32(m.attitude_body_to_enu_w));
    j["attitude_body_to_enu_x"] = if_valid(vf, EstimatedState::Attitude, f32(m.attitude_body_to_enu_x));
    j["attitude_body_to_enu_y"] = if_valid(vf, EstimatedState::Attitude, f32(m.attitude_body_to_enu_y));
    j["attitude_body_to_enu_z"] = if_valid(vf, EstimatedState::Attitude, f32(m.attitude_body_to_enu_z));
    j["angular_velocity_body_radps_x"] =
        if_valid(vf, EstimatedState::AngularRate, f32(m.angular_velocity_body_radps_x));
    j["angular_velocity_body_radps_y"] =
        if_valid(vf, EstimatedState::AngularRate, f32(m.angular_velocity_body_radps_y));
    j["angular_velocity_body_radps_z"] =
        if_valid(vf, EstimatedState::AngularRate, f32(m.angular_velocity_body_radps_z));
    return j;
}

Json inertial(const mavlink_message_t& msg, const GroundReceiveInfo& rx) {
    mavlink_hpt_inertial_t m{};
    mavlink_msg_hpt_inertial_decode(&msg, &m);
    const std::uint8_t vf = m.valid_fields;
    constexpr auto kForce = InertialMeasurement::SpecificForce;
    constexpr auto kRate = InertialMeasurement::AngularRate;

    Json j = envelope("INERTIAL", m.boot_id, m.time_us, rx);
    j["sensor_id"] = m.sensor_id;
    j["valid_fields"] = vf;
    j["specific_force_body_mps2_x"] = if_valid(vf, kForce, f32(m.specific_force_body_mps2_x));
    j["specific_force_body_mps2_y"] = if_valid(vf, kForce, f32(m.specific_force_body_mps2_y));
    j["specific_force_body_mps2_z"] = if_valid(vf, kForce, f32(m.specific_force_body_mps2_z));
    j["angular_rate_radps_x"] = if_valid(vf, kRate, f32(m.angular_rate_radps_x));
    j["angular_rate_radps_y"] = if_valid(vf, kRate, f32(m.angular_rate_radps_y));
    j["angular_rate_radps_z"] = if_valid(vf, kRate, f32(m.angular_rate_radps_z));
    j["specific_force_saturation_axes"] = m.specific_force_saturation_axes;
    j["angular_rate_saturation_axes"] = m.angular_rate_saturation_axes;
    return j;
}

Json raw_inertial(const mavlink_message_t& msg, const GroundReceiveInfo& rx) {
    mavlink_hpt_raw_inertial_t m{};
    mavlink_msg_hpt_raw_inertial_decode(&msg, &m);
    const std::uint8_t vf = m.valid_fields;
    constexpr auto kStd = RawInertialSample::StdAccel;
    constexpr auto kHighG = RawInertialSample::HighGAccel;
    constexpr auto kGyro = RawInertialSample::Gyro;

    Json j = envelope("RAW_INERTIAL", m.boot_id, m.time_us, rx);
    j["sensor_id"] = m.sensor_id;
    j["valid_fields"] = vf;
    j["std_accel_mps2_x"] = if_valid(vf, kStd, f32(m.std_accel_mps2_x));
    j["std_accel_mps2_y"] = if_valid(vf, kStd, f32(m.std_accel_mps2_y));
    j["std_accel_mps2_z"] = if_valid(vf, kStd, f32(m.std_accel_mps2_z));
    j["high_g_accel_mps2_x"] = if_valid(vf, kHighG, f32(m.high_g_accel_mps2_x));
    j["high_g_accel_mps2_y"] = if_valid(vf, kHighG, f32(m.high_g_accel_mps2_y));
    j["high_g_accel_mps2_z"] = if_valid(vf, kHighG, f32(m.high_g_accel_mps2_z));
    j["gyro_radps_x"] = if_valid(vf, kGyro, f32(m.gyro_radps_x));
    j["gyro_radps_y"] = if_valid(vf, kGyro, f32(m.gyro_radps_y));
    j["gyro_radps_z"] = if_valid(vf, kGyro, f32(m.gyro_radps_z));
    j["std_accel_saturation_axes"] = m.std_accel_saturation_axes;
    j["high_g_accel_saturation_axes"] = m.high_g_accel_saturation_axes;
    j["gyro_saturation_axes"] = m.gyro_saturation_axes;
    j["preferred_accelerometer"] = m.preferred_accelerometer;
    return j;
}

Json barometer(const mavlink_message_t& msg, const GroundReceiveInfo& rx) {
    mavlink_hpt_barometer_t m{};
    mavlink_msg_hpt_barometer_decode(&msg, &m);
    const std::uint8_t vf = m.valid_fields;

    Json j = envelope("BAROMETER", m.boot_id, m.time_us, rx);
    j["sensor_id"] = m.sensor_id;
    j["valid_fields"] = vf;
    j["pressure_pa"] = if_valid(vf, BarometerSample::Pressure, f32(m.pressure_pa));
    j["temperature_c"] = if_valid(vf, BarometerSample::Temperature, f32(m.temperature_c));
    return j;
}

Json gnss_fix(const mavlink_message_t& msg, const GroundReceiveInfo& rx) {
    mavlink_hpt_gnss_fix_t m{};
    mavlink_msg_hpt_gnss_fix_decode(&msg, &m);
    const std::uint8_t vf = m.valid_fields;
    constexpr auto kHoriz = GnssFix::HorizontalPosition;
    constexpr auto kHeight = GnssFix::Height;
    constexpr auto kVel = GnssFix::Velocity;
    constexpr auto kPosStd = GnssFix::PositionUncertainty;
    constexpr auto kVelStd = GnssFix::VelocityUncertainty;
    // Vertical position uncertainty only means something if height is valid,
    // so it needs BOTH bits (the spec calls this out).
    const bool pos_std_z_valid = (vf & kPosStd) && (vf & kHeight);

    Json j = envelope("GNSS_FIX", m.boot_id, m.time_us, rx);
    j["sensor_id"] = m.sensor_id;
    j["valid_fields"] = vf;
    j["fix_type"] = m.fix_type;
    j["satellites_used"] = if_valid(vf, GnssFix::SatelliteCount, m.satellites_used);
    j["position_latitude_deg"] = if_valid(vf, kHoriz, m.position_latitude_deg);
    j["position_longitude_deg"] = if_valid(vf, kHoriz, m.position_longitude_deg);
    j["position_height_ellipsoid_m"] = if_valid(vf, kHeight, f32(m.position_height_ellipsoid_m));
    j["velocity_enu_east_mps"] = if_valid(vf, kVel, f32(m.velocity_enu_east_mps));
    j["velocity_enu_north_mps"] = if_valid(vf, kVel, f32(m.velocity_enu_north_mps));
    j["velocity_enu_up_mps"] = if_valid(vf, kVel, f32(m.velocity_enu_up_mps));
    j["position_std_enu_m_x"] = if_valid(vf, kPosStd, f32(m.position_std_enu_m_x));
    j["position_std_enu_m_y"] = if_valid(vf, kPosStd, f32(m.position_std_enu_m_y));
    j["position_std_enu_m_z"] = pos_std_z_valid ? f32(m.position_std_enu_m_z) : Json(nullptr);
    j["velocity_std_enu_mps_x"] = if_valid(vf, kVelStd, f32(m.velocity_std_enu_mps_x));
    j["velocity_std_enu_mps_y"] = if_valid(vf, kVelStd, f32(m.velocity_std_enu_mps_y));
    j["velocity_std_enu_mps_z"] = if_valid(vf, kVelStd, f32(m.velocity_std_enu_mps_z));
    return j;
}

Json system_status(const mavlink_message_t& msg, const GroundReceiveInfo& rx) {
    mavlink_hpt_system_status_t m{};
    mavlink_msg_hpt_system_status_decode(&msg, &m);
    const std::uint8_t vf = m.valid_fields;

    Json j = envelope("SYSTEM_STATUS", m.boot_id, m.time_us, rx);
    j["valid_fields"] = vf;
    j["flight_phase"] = m.flight_phase;
    j["logging_status"] = m.logging_status;
    j["battery_voltage_v"] = if_valid(vf, SystemStatus::BatteryVoltage, f32(m.battery_voltage_v));
    j["board_temperature_c"] =
        if_valid(vf, SystemStatus::BoardTemperature, f32(m.board_temperature_c));
    j["active_faults"] = if_valid(vf, SystemStatus::Faults, m.active_faults);
    return j;
}

Json flight_event(const mavlink_message_t& msg, const GroundReceiveInfo& rx) {
    mavlink_hpt_flight_event_t m{};
    mavlink_msg_hpt_flight_event_decode(&msg, &m);

    Json j = envelope("FLIGHT_EVENT", m.boot_id, m.time_us, rx);
    j["event_id"] = m.event_id;
    j["event_type"] = m.event_type;
    j["affected_faults"] = m.affected_faults;
    return j;
}

}  // namespace

std::optional<Json> to_ui_json(const mavlink_message_t& msg, const GroundReceiveInfo& rx) {
    // msg.msgid says which message this is; pick the matching decoder.
    switch (msg.msgid) {
        case MAVLINK_MSG_ID_HPT_ESTIMATED_STATE: return estimated_state(msg, rx);
        case MAVLINK_MSG_ID_HPT_INERTIAL: return inertial(msg, rx);
        case MAVLINK_MSG_ID_HPT_RAW_INERTIAL: return raw_inertial(msg, rx);
        case MAVLINK_MSG_ID_HPT_BAROMETER: return barometer(msg, rx);
        case MAVLINK_MSG_ID_HPT_GNSS_FIX: return gnss_fix(msg, rx);
        case MAVLINK_MSG_ID_HPT_SYSTEM_STATUS: return system_status(msg, rx);
        case MAVLINK_MSG_ID_HPT_FLIGHT_EVENT: return flight_event(msg, rx);
        default: return std::nullopt;  // not part of the v1 UI stream
    }
}

}  // namespace hpt::ground
