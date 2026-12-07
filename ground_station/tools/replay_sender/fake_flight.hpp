#pragma once
// fake_flight.hpp: a made-up, very simple rocket flight  (--flight fake)
//
// Not a realistic simulation (that's what RocketPy is for). It exists so the
// whole pipeline can be exercised with no data files, and so that every
// interesting case in the data contract shows up at least once:
//
//   t = 0-2 s    Just booted. Estimator "initializing" and no GPS fix yet, so
//                most valid_fields bits are OFF (the UI sees nulls).
//   t = 2-5 s    On the pad, everything valid.
//   t = 5 s      LAUNCH. 2 s boost at 150 m/s² net upward acceleration. The
//                ±16 g standard accelerometer saturates; GPS drops to 2D.
//   t = 7 s      BURNOUT. Coast upward (gravity only, no drag).
//   ~38 s        APOGEE (~4.9 km above the pad). Drogue 1 s later.
//   descent      Drogue at 25 m/s down, MAIN at 300 m, then 6 m/s. Wind drift.
//   touchdown    LANDED, then 10 s more of on-the-ground data.
//
// The rocket stays perfectly vertical and just rolls about its long axis,
// which keeps the math simple.

#include "flight_source.hpp"
#include "replay_math.hpp"
#include "synthetic_sensors.hpp"

namespace replay {

class FakeFlight : public FlightSource {
public:
    explicit FakeFlight(std::uint32_t boot_id, double geoid_offset_m);

    std::string description() const override;
    void step_to(std::uint64_t time_us) override;
    bool finished() const override;

    std::optional<EstimatedState> estimated_state() override;
    std::optional<InertialMeasurement> inertial() override;
    std::optional<RawInertialSample> raw_inertial() override;
    std::optional<BarometerSample> barometer() override;
    std::optional<GnssFix> gnss() override;
    std::optional<SystemStatus> system_status() override;

    double altitude_agl_m() const override { return up_m_; }
    double vertical_speed_mps() const override { return v_up_; }

private:
    Vec3f specific_force_body() const;
    Vec3f angular_rate_body() const;

    Pad pad_;
    SyntheticSensors sensors_;

    bool drogue_out_ = false;
    bool main_out_ = false;
    double apogee_time_s_ = 0.0;
    double landed_time_s_ = 0.0;
    double last_t_s_ = 0.0;

    // "Truth" state, relative to the pad, in ENU.
    double east_m_ = 0.0, north_m_ = 0.0, up_m_ = 0.0;
    double v_east_ = 0.0, v_north_ = 0.0, v_up_ = 0.0;
    double a_up_ = 0.0;  // vertical acceleration (not including gravity)
    double roll_rad_ = 0.0, roll_rate_radps_ = 0.0;
};

}  // namespace replay
