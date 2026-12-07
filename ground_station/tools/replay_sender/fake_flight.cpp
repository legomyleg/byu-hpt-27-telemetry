#include "fake_flight.hpp"

#include <cmath>

namespace replay {

namespace {

// Pad: same spot as the RocketPy Spaceport America data (1371 m above sea level).
constexpr double kPadLatDeg = 32.94103529050622;
constexpr double kPadLonDeg = -106.92203686488024;
constexpr double kPadMslM = 1371.0;

// Flight profile.
constexpr double kStartupS = 2.0;      // nothing valid for the first 2 s
constexpr double kLaunchTimeS = 5.0;
constexpr double kBurnTimeS = 2.0;
constexpr double kBoostAccel = 150.0;  // m/s² net upward during boost
constexpr double kDrogueDelayS = 1.0;  // after apogee
constexpr double kDrogueSpeed = 25.0;  // m/s descent under drogue
constexpr double kMainAltitudeM = 300.0;
constexpr double kMainSpeed = 6.0;     // m/s descent under main
constexpr double kWindEastMps = 6.0;
constexpr double kWindNorthMps = 2.0;
constexpr double kAfterLandingS = 10.0;

// Acceleration that moves `value` toward `target` with time constant `tau_s`.
// Makes the parachute speeds change smoothly instead of instantly.
double approach_rate(double value, double target, double tau_s) {
    return (target - value) / tau_s;
}

}  // namespace

FakeFlight::FakeFlight(std::uint32_t boot_id, double geoid_offset_m)
    : FlightSource(boot_id), pad_{kPadLatDeg, kPadLonDeg, kPadMslM + geoid_offset_m} {}

std::string FakeFlight::description() const {
    return "fake: made-up flight, ~4.9 km apogee, drogue + main";
}

bool FakeFlight::finished() const {
    return phase_ == FlightPhase::Landed && now_s() - landed_time_s_ >= kAfterLandingS;
}

// ---------------------------------------------------------------------------
// Physics: one small time step. Euler integration means
// "new position = old position + velocity × dt". Crude, but plenty for fake
// data at 30 steps per second.
// ---------------------------------------------------------------------------
void FakeFlight::step_to(std::uint64_t time_us) {
    time_us_ = time_us;
    const double t = now_s();
    const double dt = t - last_t_s_;
    last_t_s_ = t;
    if (dt <= 0.0) return;

    // --- Phase changes (each one raises a FlightEvent) -----------------------
    if (phase_ == FlightPhase::OnPad && t >= kLaunchTimeS) {
        phase_ = FlightPhase::Boost;
        raise_event(FlightEventType::Launch);
    } else if (phase_ == FlightPhase::Boost && t >= kLaunchTimeS + kBurnTimeS) {
        phase_ = FlightPhase::Coast;
        raise_event(FlightEventType::Burnout);
    } else if (phase_ == FlightPhase::Coast && v_up_ <= 0.0) {
        phase_ = FlightPhase::Descent;
        apogee_time_s_ = t;
        raise_event(FlightEventType::Apogee);
    } else if (phase_ == FlightPhase::Descent) {
        if (!drogue_out_ && t >= apogee_time_s_ + kDrogueDelayS) {
            drogue_out_ = true;
            raise_event(FlightEventType::DrogueDeployment);
        }
        if (drogue_out_ && !main_out_ && up_m_ <= kMainAltitudeM) {
            main_out_ = true;
            raise_event(FlightEventType::MainDeployment);
        }
        if (up_m_ <= 0.0) {
            phase_ = FlightPhase::Landed;
            landed_time_s_ = t;
            raise_event(FlightEventType::Landed);
        }
    }

    // --- Accelerations for the current phase ---------------------------------
    double a_east = 0.0;
    double a_north = 0.0;
    switch (phase_) {
        case FlightPhase::Boost:
            a_up_ = kBoostAccel;
            roll_rate_radps_ = 1.0;
            break;
        case FlightPhase::Coast:
            a_up_ = -kGravity;  // ballistic, no drag
            break;
        case FlightPhase::Descent:
            if (main_out_) {
                a_up_ = approach_rate(v_up_, -kMainSpeed, 1.5);
            } else if (drogue_out_) {
                a_up_ = approach_rate(v_up_, -kDrogueSpeed, 1.5);
            } else {
                a_up_ = -kGravity;  // the second between apogee and drogue
            }
            a_east = approach_rate(v_east_, kWindEastMps, 3.0);
            a_north = approach_rate(v_north_, kWindNorthMps, 3.0);
            roll_rate_radps_ = 0.3;
            break;
        case FlightPhase::OnPad:
        case FlightPhase::Landed:
        case FlightPhase::Unknown:
            a_up_ = 0.0;
            v_east_ = v_north_ = v_up_ = 0.0;
            roll_rate_radps_ = 0.0;
            break;
    }

    // --- Integrate --------------------------------------------------------------
    v_east_ += a_east * dt;
    v_north_ += a_north * dt;
    v_up_ += a_up_ * dt;
    east_m_ += v_east_ * dt;
    north_m_ += v_north_ * dt;
    up_m_ += v_up_ * dt;
    roll_rad_ = std::fmod(roll_rad_ + roll_rate_radps_ * dt, 2.0 * kPi);
    if (phase_ == FlightPhase::Landed) up_m_ = 0.0;
}

// What an accelerometer feels, in body axes: "specific force" = acceleration
// minus gravity. Sitting still on the pad it reads +9.8 m/s² UP (the pad
// pushing on it); in free fall it reads ~0. The rocket stays vertical, so
// body Z = up and the horizontal parts are ~0.
Vec3f FakeFlight::specific_force_body() const {
    const bool on_ground = phase_ == FlightPhase::OnPad || phase_ == FlightPhase::Landed;
    const double up = on_ground ? kGravity : a_up_ + kGravity;
    return {0.0F, 0.0F, static_cast<float>(up)};
}

Vec3f FakeFlight::angular_rate_body() const {
    return {0.0F, 0.0F, static_cast<float>(roll_rate_radps_)};
}

// ---------------------------------------------------------------------------
// Messages
// ---------------------------------------------------------------------------

std::optional<EstimatedState> FakeFlight::estimated_state() {
    EstimatedState s{};
    s.time = now();

    if (now_s() < kStartupS) {
        // Just booted: no solution yet. All valid bits off -> all nulls in the UI.
        s.status = EstimatorStatus::Initializing;
        s.valid_fields = 0;
        return s;
    }

    s.status = EstimatorStatus::Running;
    s.valid_fields = EstimatedState::Position | EstimatedState::Velocity |
                     EstimatedState::Attitude | EstimatedState::AngularRate |
                     EstimatedState::PositionUncertainty | EstimatedState::VelocityUncertainty |
                     EstimatedState::AttitudeUncertainty;
    s.position = enu_to_geodetic(pad_, east_m_, north_m_, up_m_);
    s.velocity_enu = {static_cast<float>(v_east_), static_cast<float>(v_north_),
                      static_cast<float>(v_up_)};
    // A rotation of `roll` about the body Z axis: (cos(roll/2), 0, 0, sin(roll/2)).
    s.attitude_body_to_enu = to_contract({std::cos(roll_rad_ / 2.0), 0.0, 0.0,
                                          std::sin(roll_rad_ / 2.0)});
    s.angular_velocity_body_radps = angular_rate_body();
    s.position_std_enu_m = {1.0F, 1.0F, 2.0F};
    s.velocity_std_enu_mps = {0.2F, 0.2F, 0.3F};
    s.attitude_std_body_rad = {0.01F, 0.01F, 0.02F};
    return s;
}

std::optional<InertialMeasurement> FakeFlight::inertial() {
    return sensors_.inertial(now(), specific_force_body(), angular_rate_body());
}

std::optional<RawInertialSample> FakeFlight::raw_inertial() {
    return sensors_.raw_inertial(now(), specific_force_body(), angular_rate_body());
}

std::optional<BarometerSample> FakeFlight::barometer() {
    return sensors_.barometer(now(), kPadMslM + up_m_);
}

std::optional<GnssFix> FakeFlight::gnss() {
    if (now_s() < kStartupS) {
        // Still searching for satellites: only the satellite count is valid.
        GnssFix g{};
        g.time = now();
        g.fix_type = GnssFixType::NoFix;
        g.satellites_used = 3;
        g.valid_fields = GnssFix::SatelliteCount;
        return g;
    }
    const VelocityEnu v{static_cast<float>(v_east_), static_cast<float>(v_north_),
                        static_cast<float>(v_up_)};
    return sensors_.gnss(now(), enu_to_geodetic(pad_, east_m_, north_m_, up_m_), v,
                         phase_ == FlightPhase::Boost);
}

std::optional<SystemStatus> FakeFlight::system_status() {
    SystemStatus s{};
    s.time = now();
    s.valid_fields = SystemStatus::BatteryVoltage | SystemStatus::BoardTemperature |
                     SystemStatus::Faults;
    s.flight_phase = phase_;
    s.logging_status = LoggingStatus::Recording;
    s.battery_voltage_v = static_cast<float>(8.2 - 0.0005 * now_s());  // slow drain
    s.board_temperature_c = static_cast<float>(32.0 + 0.01 * now_s());
    s.active_faults = 0;
    return s;
}

}  // namespace replay
