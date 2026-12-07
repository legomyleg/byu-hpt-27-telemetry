#pragma once
// rocketpy_flight.hpp: replay a RocketPy simulated trajectory  (--flight rocketpy)
//
// Source: the repo's tests/fixtures/trajectories/escalante_spaceport_geodetic.json
//   Each record: timestamp (s), latitude, longitude, altitude (m above SEA
//   LEVEL), and the body-to-ENU quaternion qw/qx/qy/qz. RocketPy uses the same
//   body axes as the data contract (+Z out the nose), so the quaternion can be
//   used directly.
//
// What the file does NOT have, and how we fill it in:
//   - velocity and acceleration: worked out from how the position changes
//   - spin rate: worked out from how the quaternion changes
//   - sensor readings (IMU, barometer, GPS): generated from that "true" motion
//     by SyntheticSensors (noise, saturation, GPS 2D fix during boost)
//   - events: launch at t=0, burnout when the accelerometer reading turns
//     negative (drag), apogee at max altitude, landed at the last record
//
// This particular simulation has no parachutes (ballistic descent), so there
// are no drogue/main events. The estimator is "perfect": ESTIMATED_STATE is the
// simulation truth itself.

#include "flight_source.hpp"
#include "replay_math.hpp"
#include "synthetic_sensors.hpp"

#include <string>
#include <vector>

namespace replay {

class RocketPyFlight : public FlightSource {
public:
    RocketPyFlight(std::uint32_t boot_id, const std::string& json_path, double geoid_offset_m);

    std::string description() const override;
    void step_to(std::uint64_t time_us) override;
    bool finished() const override;

    std::optional<EstimatedState> estimated_state() override;
    std::optional<InertialMeasurement> inertial() override;
    std::optional<RawInertialSample> raw_inertial() override;
    std::optional<BarometerSample> barometer() override;
    std::optional<GnssFix> gnss() override;
    std::optional<SystemStatus> system_status() override;

    double altitude_agl_m() const override { return now_.up; }
    double vertical_speed_mps() const override { return now_.v_up; }

private:
    // Full "true" state at one instant, relative to the pad, in ENU.
    struct State {
        double east = 0, north = 0, up = 0;        // m
        double v_east = 0, v_north = 0, v_up = 0;  // m/s
        double a_east = 0, a_north = 0, a_up = 0;  // m/s², not including gravity
        Quat q;                                    // body -> ENU
        Vec3f rate_body{};                         // rad/s
    };

    void load(const std::string& json_path);
    State state_at(double flight_time_s) const;
    Vec3f specific_force_body(const State& s) const;

    Pad pad_{};
    double pad_msl_m_ = 0.0;
    SyntheticSensors sensors_;

    // The trajectory resampled every kGridDt seconds (flight time 0 = launch).
    std::vector<State> grid_;
    double end_time_s_ = 0.0;
    double burnout_time_s_ = 0.0;
    double apogee_time_s_ = 0.0;

    State now_;  // state at the current time, updated by step_to()
};

}  // namespace replay
