#pragma once

#include <cstdint>

namespace hpt::data {

struct MessageTime {
    std::uint32_t boot_id{}; // Changes on every flight-computer boot.
    std::uint64_t time_us{}; // Monotonic microseconds since boot.
};

} // namespace hpt::data
