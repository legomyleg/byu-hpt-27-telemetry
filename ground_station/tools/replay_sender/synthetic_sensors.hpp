#pragma once
// synthetic_sensors.hpp: pretend sensors.
//
// Given the TRUE motion of the rocket (from made-up physics or a RocketPy
// simulation), produce what our sensors would plausibly report: add noise,
// clip at each sensor's range (setting the saturation bits), rotate into the
// IMU chip's own axes, and degrade the GPS fix during boost.
//
// The Blue Raven replay doesn't use this; it has real sensor readings.

#include <hpt/telemetry.hpp>

#include <random>

namespace replay {

using namespace hpt::telemetry;

class SyntheticSensors {
public:
    // Sensor ranges. The standard accelerometer saturates during a hard boost
    // (e.g. RocketPy peaks around 23 g), which exercises the saturation bits.
    static constexpr float kStdAccelLimitMps2 = 16.0F * 9.80665F;    // ±16 g
    static constexpr float kHighGAccelLimitMps2 = 200.0F * 9.80665F;  // ±200 g
    static constexpr float kGyroLimitRadps = 34.9F;                    // ±2000 °/s

    // Calibrated IMU in body axes (+Z out the nose).
    InertialMeasurement inertial(const MessageTime& time, const Vec3f& specific_force_body,
                                 const Vec3f& angular_rate_body);

    // Same motion as the raw library readings in the IMU chip's own axes.
    RawInertialSample raw_inertial(const MessageTime& time, const Vec3f& specific_force_body,
                                   const Vec3f& angular_rate_body);

    BarometerSample barometer(const MessageTime& time, double altitude_msl_m);

    // `boosting`: GPS receivers lose their 3D fix under high acceleration.
    GnssFix gnss(const MessageTime& time, const GeodeticPosition& position,
                 const VelocityEnu& velocity, bool boosting);

    float noise(float std_dev);

private:
    std::mt19937 rng_{12345};  // fixed seed: same "noise" every run
};

}  // namespace replay
