#pragma once

#include <cstdint>

namespace hpt::data {

// Ground-side only: never transmitted. Attached by the ground station
// to every decoded message on receipt, for latency and link health.
struct GroundReceiveInfo {
    std::uint64_t ground_rx_unix_us{}; // Ground wall-clock receive time (UTC, microseconds).
    std::uint8_t link_seq{};           // MAVLink packet sequence number as received.
};

} // namespace hpt::data
