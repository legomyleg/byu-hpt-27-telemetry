#pragma once

#include <cstdint>
#include <hpt/data/MessageTime.hpp>

namespace hpt::data {

enum class FlightEventType : std::uint8_t {
    Unknown          = 0,
    Launch           = 1,
    Burnout          = 2,
    Apogee           = 3,
    DrogueDeployment = 4,
    MainDeployment   = 5,
    Landed           = 6,
    FaultRaised      = 7,
    FaultCleared     = 8,
};

struct FlightEvent {
    MessageTime time{}; // Occurrence time.

    // Unique per boot and sender. Retransmissions preserve ID and time.
    std::uint32_t event_id{};
    FlightEventType event_type{FlightEventType::Unknown};

    // FaultFlag bits for fault events; zero for other event types.
    std::uint32_t affected_faults{};

    // Events report onboard detection, not commands or independent
    // confirmation that a physical deployment occurred.
};

} // namespace hpt::data
