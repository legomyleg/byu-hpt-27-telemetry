#pragma once

#include <cstdint>

namespace hpt::data {

namespace AxisMask {
    constexpr std::uint8_t X = 0b001;
    constexpr std::uint8_t Y = 0b010;
    constexpr std::uint8_t Z = 0b100;
} // namespace AxisMask

} // namespace hpt::data
