#pragma once
// flight_source.hpp: "something that can play a flight".
//
// The sender's main loop doesn't know where the data comes from. It just
// asks a FlightSource, 30 times a second, "what are the readings now?". Each
// data set is one class implementing this interface:
//
//   FakeFlight      made-up physics (tools/replay_sender/fake_flight.*)
//   RocketPyFlight  RocketPy simulated trajectory (repo's tests/fixtures/trajectories/)
//   BlueRavenFlight real flight log from the Blue Raven (test_data/*.csv)
//
// Every source converts its own format into the SAME data-contract structs,
// so from here on (MAVLink, backend, JSON, UI) nothing knows or cares which
// flight is playing. Sources differ only in which fields they can fill in.
//
// A reading the source simply doesn't have returns std::nullopt, and that
// message is not sent at all. Example: the Blue Raven has no GPS, so a
// Blue Raven replay sends no GNSS_FIX messages.

#include <hpt/telemetry.hpp>

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace replay {

using namespace hpt::telemetry;

class FlightSource {
public:
    explicit FlightSource(std::uint32_t boot_id) : boot_id_(boot_id) {}
    virtual ~FlightSource() = default;

    // One-line description for the console.
    virtual std::string description() const = 0;

    // Advance to `time_us` (microseconds since "boot"). Called with steadily
    // increasing times. Sources raise FlightEvents in here.
    virtual void step_to(std::uint64_t time_us) = 0;

    // True once the source has nothing more to play.
    virtual bool finished() const = 0;

    // Readings at the current time. nullopt = "this source doesn't have it".
    virtual std::optional<EstimatedState> estimated_state() = 0;
    virtual std::optional<InertialMeasurement> inertial() = 0;
    virtual std::optional<RawInertialSample> raw_inertial() = 0;
    virtual std::optional<BarometerSample> barometer() = 0;
    virtual std::optional<GnssFix> gnss() = 0;
    virtual std::optional<SystemStatus> system_status() = 0;

    // For the console progress line only.
    virtual double altitude_agl_m() const = 0;
    virtual double vertical_speed_mps() const = 0;

    FlightPhase phase() const { return phase_; }

    // Events raised since the last call (usually none).
    std::vector<FlightEvent> take_new_events() {
        std::vector<FlightEvent> out;
        out.swap(new_events_);
        return out;
    }

protected:
    MessageTime now() const { return {boot_id_, time_us_}; }
    double now_s() const { return static_cast<double>(time_us_) / 1e6; }

    // Records an event with the next event_id, at the current time or at
    // `at_us` if the data says exactly when it happened.
    void raise_event(FlightEventType type, std::optional<std::uint64_t> at_us = std::nullopt) {
        FlightEvent e{};
        e.time = {boot_id_, at_us.value_or(time_us_)};
        e.event_id = next_event_id_++;
        e.event_type = type;
        new_events_.push_back(e);
    }

    std::uint32_t boot_id_;
    std::uint64_t time_us_ = 0;
    FlightPhase phase_ = FlightPhase::OnPad;

private:
    std::uint32_t next_event_id_ = 1;
    std::vector<FlightEvent> new_events_;
};

}  // namespace replay
