#pragma once

#include <cstdint>
#include <hpt/data/AxisMask.hpp>
#include <hpt/data/MessageTime.hpp>
#include <hpt/data/Vec3.hpp>

namespace hpt::data {

enum class AccelSrc : std::uint8_t {
    None = 0,
    Std = 1,
    HighG = 2,
};

// Separate messages/sensor IDs for independently sampled accelerometers.
// A high-g-only sample leaves Gyro unset.
struct RawInertialSample {
    enum ValidField : std::uint8_t {
        StdAccel   = 1U << 0,
        HighGAccel = 1U << 1,
        Gyro       = 1U << 2,
    };

    MessageTime time{};
    std::uint8_t sensor_id{};
    std::uint8_t valid_fields{};

    // Library readings in each sensor's own axes.
    Vec3f std_accel_mps2{};
    Vec3f high_g_accel_mps2{};
    Vec3f gyro_radps{};

    std::uint8_t std_accel_saturation_axes{};
    std::uint8_t high_g_accel_saturation_axes{};
    std::uint8_t gyro_saturation_axes{};

    AccelSrc preferred_accelerometer{
        AccelSrc::None
    };
};

} // namespace hpt::data
