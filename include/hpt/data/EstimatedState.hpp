#pragma once

#include <cstdint>
#include <hpt/data/BodyToEnuQuaternion.hpp>
#include <hpt/data/GeodeticPosition.hpp>
#include <hpt/data/MessageTime.hpp>
#include <hpt/data/Vec3.hpp>
#include <hpt/data/VelocityEnu.hpp>

namespace hpt::data {

enum class EstimatorStatus : std::uint8_t {
    Unknown      = 0,
    Initializing = 1,
    Running      = 2,
    Degraded     = 3,
    Failed       = 4,
};

// One coherent solution at time.time_us.
struct EstimatedState {
    enum ValidField : std::uint8_t {
        Position            = 1U << 0,
        Velocity            = 1U << 1,
        Attitude            = 1U << 2,
        AngularRate         = 1U << 3,
        PositionUncertainty = 1U << 4,
        VelocityUncertainty = 1U << 5,
        AttitudeUncertainty = 1U << 6,
    };

    MessageTime time{}; // Estimate time.
    std::uint8_t valid_fields{};
    EstimatorStatus status{EstimatorStatus::Unknown};

    GeodeticPosition position{};
    VelocityEnu velocity_enu{};
    BodyToEnuQuaternion attitude_body_to_enu{};
    Vec3f angular_velocity_body_radps{}; // Bias-corrected.

    Vec3f position_std_enu_m{};
    Vec3f velocity_std_enu_mps{};
    Vec3f attitude_std_body_rad{}; // Small-angle body X/Y/Z error.
};

} // namespace hpt::data
