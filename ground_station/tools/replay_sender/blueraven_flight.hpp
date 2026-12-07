#pragma once
// blueraven_flight.hpp: replay a real Featherweight Blue Raven flight log
//                       (--flight blueraven)
//
// Sources:
//   test_data/Primary_highrate.csv  500 Hz: gyro (°/s), accel (g), quaternion
//   test_data/Primary_lowrate.csv    50 Hz: barometer (atm, feet), temperature
//                                    (°F), battery, vertical velocity (ft/s),
//                                    and the Blue Raven's own event flags
//
// Unlike the other sources these are REAL sensor readings, so nothing is
// synthesized for the IMU or barometer; values are only converted:
//   - units to SI (g -> m/s², °/s -> rad/s, ft -> m, atm -> Pa, °F -> °C)
//   - axes: the Blue Raven's X axis points out the nose. The contract's body
//     frame has +Z out the nose, so body (x, y, z) = Blue Raven (Y, Z, X).
//
// What the Blue Raven does NOT have, and what that means for the messages:
//   - No GPS. No GNSS_FIX messages are sent at all.
//   - No horizontal position. ESTIMATED_STATE status is "Degraded"; latitude/
//     longitude are held at the pad (--pad-lat/--pad-lon); east/north velocity
//     is 0. Height and vertical speed are real (from the barometer).
//   - No compass heading. Its attitude is relative to how it sat on the pad,
//     so we assume its Y axis pointed east at launch.
//   - Its own inertial velocity/altitude go badly wrong after apogee (it
//     tumbles under the parachute). Vertical speed therefore comes from the
//     Blue Raven's inertial estimate until apogee, then from the barometer.

#include "flight_source.hpp"
#include "replay_math.hpp"

#include <string>
#include <vector>

namespace replay {

class BlueRavenFlight : public FlightSource {
public:
    BlueRavenFlight(std::uint32_t boot_id, const std::string& data_dir, double pad_lat_deg,
                    double pad_lon_deg, double geoid_offset_m);

    std::string description() const override;
    void step_to(std::uint64_t time_us) override;
    bool finished() const override;

    std::optional<EstimatedState> estimated_state() override;
    std::optional<InertialMeasurement> inertial() override;
    std::optional<RawInertialSample> raw_inertial() override;
    std::optional<BarometerSample> barometer() override;
    std::optional<GnssFix> gnss() override;
    std::optional<SystemStatus> system_status() override;

    double altitude_agl_m() const override;
    double vertical_speed_mps() const override;

private:
    struct ScheduledEvent {
        double flight_time_s;  // Blue Raven "Flight_Time" (0 = liftoff)
        FlightEventType type;
        FlightPhase phase_after;
    };

    void load_highrate(const std::string& path);
    void load_lowrate(const std::string& path);
    double flight_time() const { return now_s() + start_time_s_; }

    Pad pad_{};
    double start_time_s_ = 0.0;  // flight time of the first sample (negative: before liftoff)
    double end_time_s_ = 0.0;

    // High-rate (500 Hz) columns, already in SI units and contract body axes.
    std::vector<double> hr_t_;
    std::vector<Vec3f> hr_accel_body_;  // m/s²  (specific force)
    std::vector<Vec3f> hr_accel_raw_;   // m/s²  (Blue Raven's own axes)
    std::vector<Vec3f> hr_gyro_body_;   // rad/s
    std::vector<Vec3f> hr_gyro_raw_;    // rad/s (Blue Raven's own axes)
    std::vector<Quat> hr_attitude_;     // body -> ENU

    // Low-rate (50 Hz) columns.
    std::vector<double> lr_t_;
    std::vector<double> lr_pressure_pa_;
    std::vector<double> lr_temperature_c_;
    std::vector<double> lr_battery_v_;
    std::vector<double> lr_altitude_agl_m_;
    std::vector<double> lr_v_up_mps_;  // inertial until apogee, then barometric

    std::vector<ScheduledEvent> events_;  // in time order
    std::size_t next_event_ = 0;
    std::size_t hr_i_ = 0;  // nearest high-rate row to "now"
    std::size_t lr_i_ = 0;  // nearest low-rate row to "now"
};

}  // namespace replay
