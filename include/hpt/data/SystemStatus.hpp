#pragma once

#include <cstdint>
#include <hpt/data/MessageTime.hpp>

namespace hpt::data {

enum class FlightPhase : std::uint8_t {
    Unknown = 0,
    OnPad   = 1,
    Boost   = 2,
    Coast   = 3,
    Descent = 4,
    Landed  = 5,
};

enum class LoggingStatus : std::uint8_t {
    Unknown   = 0,
    Stopped   = 1,
    Recording = 2,
    Failed    = 3,
};

enum FaultFlag : std::uint32_t {
    ImuFault                = 1U << 0,
    HighGAccelerometerFault = 1U << 1,
    BarometerFault          = 1U << 2,
    MagnetometerFault       = 1U << 3,
    GnssFault               = 1U << 4,
    StorageFault            = 1U << 5,
    EstimatorFault          = 1U << 6,
    LowBatteryFault         = 1U << 7,
};

struct SystemStatus {
    enum ValidField : std::uint8_t {
        BatteryVoltage   = 1U << 0,
        BoardTemperature = 1U << 1,
        Faults           = 1U << 2,
    };

    MessageTime time{}; // Snapshot time.
    std::uint8_t valid_fields{};

    FlightPhase flight_phase{FlightPhase::Unknown};
    LoggingStatus logging_status{LoggingStatus::Unknown};

    float battery_voltage_v{};
    float board_temperature_c{};
    std::uint32_t active_faults{}; // Combined FaultFlag bits.
};

} // namespace hpt::data
