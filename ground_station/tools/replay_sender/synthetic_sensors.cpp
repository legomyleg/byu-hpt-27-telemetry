#include "synthetic_sensors.hpp"

#include "replay_math.hpp"

#include <cmath>

namespace replay {

namespace {

// Clamps an axis to the sensor's range and sets that axis's saturation bit.
float clamp_axis(float v, float limit, std::uint8_t axis_bit, std::uint8_t& saturation) {
    if (std::fabs(v) >= limit) {
        saturation |= axis_bit;
        return std::copysign(limit, v);
    }
    return v;
}

Vec3f clamp(const Vec3f& v, float limit, std::uint8_t& saturation) {
    return {clamp_axis(v.x, limit, AxisMask::X, saturation),
            clamp_axis(v.y, limit, AxisMask::Y, saturation),
            clamp_axis(v.z, limit, AxisMask::Z, saturation)};
}

// The pretend IMU chip is mounted sideways on the board, with its X axis
// pointing out the nose. Raw readings are in the CHIP's axes; the "adjusted"
// INERTIAL message is in rocket-body axes. This is the mounting rotation:
//   sensor_x = body_z,  sensor_y = body_y,  sensor_z = -body_x
Vec3f body_to_sensor(const Vec3f& b) { return {b.z, b.y, -b.x}; }

}  // namespace

float SyntheticSensors::noise(float std_dev) {
    std::normal_distribution<float> dist(0.0F, std_dev);
    return dist(rng_);
}

InertialMeasurement SyntheticSensors::inertial(const MessageTime& time,
                                               const Vec3f& specific_force_body,
                                               const Vec3f& angular_rate_body) {
    InertialMeasurement m{};
    m.time = time;
    m.sensor_id = 0;
    m.valid_fields = InertialMeasurement::SpecificForce | InertialMeasurement::AngularRate;

    const Vec3f sf{specific_force_body.x + noise(0.05F), specific_force_body.y + noise(0.05F),
                   specific_force_body.z + noise(0.05F)};
    const Vec3f w{angular_rate_body.x + noise(0.002F), angular_rate_body.y + noise(0.002F),
                  angular_rate_body.z + noise(0.002F)};
    // The calibrated measurement uses the high-g accel's range, so it only
    // saturates in truly extreme cases.
    m.specific_force_body_mps2 = clamp(sf, kHighGAccelLimitMps2, m.specific_force_saturation_axes);
    m.angular_rate_radps = clamp(w, kGyroLimitRadps, m.angular_rate_saturation_axes);
    return m;
}

RawInertialSample SyntheticSensors::raw_inertial(const MessageTime& time,
                                                 const Vec3f& specific_force_body,
                                                 const Vec3f& angular_rate_body) {
    RawInertialSample r{};
    r.time = time;
    r.sensor_id = 0;
    r.valid_fields = RawInertialSample::StdAccel | RawInertialSample::HighGAccel |
                     RawInertialSample::Gyro;

    const Vec3f sf = body_to_sensor(specific_force_body);
    const Vec3f w = body_to_sensor(angular_rate_body);

    // Standard accelerometer: low noise, limited range.
    r.std_accel_mps2 = clamp({sf.x + noise(0.05F), sf.y + noise(0.05F), sf.z + noise(0.05F)},
                             kStdAccelLimitMps2, r.std_accel_saturation_axes);
    // High-g accelerometer: noisier, but covers the whole flight.
    r.high_g_accel_mps2 = clamp({sf.x + noise(0.5F), sf.y + noise(0.5F), sf.z + noise(0.5F)},
                                kHighGAccelLimitMps2, r.high_g_accel_saturation_axes);
    r.gyro_radps = clamp({w.x + noise(0.002F), w.y + noise(0.002F), w.z + noise(0.002F)},
                         kGyroLimitRadps, r.gyro_saturation_axes);

    // Trust the standard accel unless it's maxed out.
    r.preferred_accelerometer = r.std_accel_saturation_axes != 0 ? AccelSrc::HighG : AccelSrc::Std;
    return r;
}

BarometerSample SyntheticSensors::barometer(const MessageTime& time, double altitude_msl_m) {
    BarometerSample b{};
    b.time = time;
    b.sensor_id = 0;
    b.valid_fields = BarometerSample::Pressure | BarometerSample::Temperature;
    b.pressure_pa = static_cast<float>(standard_pressure_pa(altitude_msl_m)) + noise(3.0F);
    b.temperature_c = 30.0F + noise(0.05F);
    return b;
}

GnssFix SyntheticSensors::gnss(const MessageTime& time, const GeodeticPosition& position,
                               const VelocityEnu& velocity, bool boosting) {
    GnssFix g{};
    g.time = time;
    g.sensor_id = 0;

    g.position = position;
    g.position.latitude_deg += noise(1.5F) / 111'000.0;  // ~1.5 m (111 km per degree)
    g.position.longitude_deg += noise(1.5F) / 93'000.0;
    g.position.height_ellipsoid_m += noise(3.0F);
    g.velocity_enu = {velocity.east_mps + noise(0.1F), velocity.north_mps + noise(0.1F),
                      velocity.up_mps + noise(0.2F)};
    g.position_std_enu_m = {1.5F, 1.5F, 3.0F};
    g.velocity_std_enu_mps = {0.1F, 0.1F, 0.2F};

    if (boosting) {
        // 2D fix: height is NOT valid, so the UI gets null for it.
        g.fix_type = GnssFixType::Fix2D;
        g.satellites_used = 7;
        g.valid_fields = GnssFix::HorizontalPosition | GnssFix::Velocity |
                         GnssFix::PositionUncertainty | GnssFix::VelocityUncertainty |
                         GnssFix::SatelliteCount;
    } else {
        g.fix_type = GnssFixType::Fix3D;
        g.satellites_used = 12;
        g.valid_fields = GnssFix::HorizontalPosition | GnssFix::Height | GnssFix::Velocity |
                         GnssFix::PositionUncertainty | GnssFix::VelocityUncertainty |
                         GnssFix::SatelliteCount;
    }
    return g;
}

}  // namespace replay
