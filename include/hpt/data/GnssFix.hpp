#pragma once

#include <cstdint>
#include <hpt/data/GeodeticPosition.hpp>
#include <hpt/data/MessageTime.hpp>
#include <hpt/data/Vec3.hpp>
#include <hpt/data/VelocityEnu.hpp>

namespace hpt::data {

enum class GnssFixType : std::uint8_t {
    Unknown      = 0,
    NoFix        = 1,
    Fix2D        = 2,
    Fix3D        = 3,
};

struct GnssFix {
    enum ValidField : std::uint8_t {
        HorizontalPosition  = 1U << 0,
        Height              = 1U << 1,
        Velocity            = 1U << 2,
        PositionUncertainty = 1U << 3,
        VelocityUncertainty = 1U << 4,
        SatelliteCount      = 1U << 5,
    };

    MessageTime time{}; // GNSS solution epoch mapped to boot clock.
    std::uint8_t sensor_id{};
    std::uint8_t valid_fields{};

    GnssFixType fix_type{GnssFixType::Unknown};
    std::uint8_t satellites_used{};

    GeodeticPosition position{};
    VelocityEnu velocity_enu{};

    // Components are east/north/up.
    // Ignore vertical position uncertainty without valid Height.
    Vec3f position_std_enu_m{};
    Vec3f velocity_std_enu_mps{};
};

} // namespace hpt::data
