#pragma once

#include <cstdint>
#include <hpt/data/MessageTime.hpp>

namespace hpt::data {

struct BarometerSample {
    enum ValidField : std::uint8_t {
        Pressure    = 1U << 0,
        Temperature = 1U << 1,
    };

    MessageTime time{}; // Acquisition time.
    std::uint8_t sensor_id{};
    std::uint8_t valid_fields{};

    float pressure_pa{};
    float temperature_c{};
};

} // namespace hpt::data
