#pragma once

#include <cstdint>
#include <hpt/data/AxisMask.hpp>
#include <hpt/data/MessageTime.hpp>
#include <hpt/data/Vec3.hpp>

namespace hpt::data {

struct InertialMeasurement {
    enum ValidField : std::uint8_t {
        SpecificForce = 1U << 0,
        AngularRate   = 1U << 1,
    };

    MessageTime time{}; // Preserve the original collection-cycle timestamp.
    std::uint8_t sensor_id{};
    std::uint8_t valid_fields{};

    // Calibrated readings in rocket-body axes.
    // Acceleration remains specific force; no gravity removal or fusion.
    Vec3f specific_force_body_mps2{};
    Vec3f angular_rate_radps{};

    std::uint8_t specific_force_saturation_axes{};
    std::uint8_t angular_rate_saturation_axes{};
};

} // namespace hpt::data
