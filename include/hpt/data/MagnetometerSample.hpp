#pragma once

#include <cstdint>
#include <hpt/data/AxisMask.hpp>
#include <hpt/data/MessageTime.hpp>
#include <hpt/data/Vec3.hpp>

namespace hpt::data {

struct MagnetometerSample {
    enum ValidField : std::uint8_t {
        MagneticField = 1U << 0,
    };

    MessageTime time{}; // Acquisition time.
    std::uint8_t sensor_id{};
    std::uint8_t valid_fields{};

    Vec3f magnetic_field_body_uT{};
    std::uint8_t saturation_axes{}; // X/Y/Z bits as above.
};

} // namespace hpt::data
