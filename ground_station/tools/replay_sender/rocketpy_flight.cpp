#include "rocketpy_flight.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <stdexcept>

namespace replay {

namespace {

constexpr double kPadHoldS = 5.0;       // "boot" this long before launch
constexpr double kAfterLandingS = 10.0;  // keep sending this long after landing
constexpr double kGridDt = 0.01;        // resample every 10 ms
// Derivatives are taken across ±0.1 s (10 grid steps). Wider = smoother but
// blurrier; 0.1 s keeps the burn's shape while hiding the file's uneven steps.
constexpr int kDiffSteps = 10;

}  // namespace

RocketPyFlight::RocketPyFlight(std::uint32_t boot_id, const std::string& json_path,
                               double geoid_offset_m)
    : FlightSource(boot_id) {
    load(json_path);
    pad_.height_ellipsoid_m = pad_msl_m_ + geoid_offset_m;
}

std::string RocketPyFlight::description() const {
    char buf[160];
    std::snprintf(buf, sizeof(buf),
                  "rocketpy: Spaceport America sim, ballistic (no chutes), apogee %.0f m at "
                  "T+%.1f s, %.0f s of data",
                  grid_[static_cast<std::size_t>(apogee_time_s_ / kGridDt)].up, apogee_time_s_,
                  end_time_s_);
    return buf;
}

// ---------------------------------------------------------------------------
// Loading: read the file, then build an evenly spaced table with velocities,
// accelerations and spin rates filled in.
// ---------------------------------------------------------------------------
void RocketPyFlight::load(const std::string& json_path) {
    std::ifstream file(json_path);
    if (!file) throw std::runtime_error("cannot open " + json_path);
    const nlohmann::json records = nlohmann::json::parse(file);
    if (records.size() < 2) throw std::runtime_error("too few records in " + json_path);

    // 1. Raw records -> ENU metres from the pad (the first record is the pad).
    const auto& first = records.front();
    pad_.latitude_deg = first.at("latitude").get<double>();
    pad_.longitude_deg = first.at("longitude").get<double>();
    pad_msl_m_ = first.at("altitude").get<double>();

    std::vector<double> t, east, north, up;
    std::vector<Quat> q;
    for (const auto& r : records) {
        double e = 0, n = 0;
        geodetic_to_enu(pad_, r.at("latitude").get<double>(), r.at("longitude").get<double>(), e, n);
        t.push_back(r.at("timestamp").get<double>());
        east.push_back(e);
        north.push_back(n);
        up.push_back(r.at("altitude").get<double>() - pad_msl_m_);
        q.push_back(normalized({r.at("qw").get<double>(), r.at("qx").get<double>(),
                                r.at("qy").get<double>(), r.at("qz").get<double>()}));
    }
    end_time_s_ = t.back();

    // 2. Resample onto an even grid. The file's own steps vary from 0.6 ms to
    //    0.28 s, which would make the derivatives below very jumpy.
    const std::size_t n = static_cast<std::size_t>(end_time_s_ / kGridDt) + 1;
    grid_.resize(n);
    for (std::size_t i = 0; i < n; ++i) {
        const Bracket b = bracket(t, static_cast<double>(i) * kGridDt);
        grid_[i].east = lerp(east, b);
        grid_[i].north = lerp(north, b);
        grid_[i].up = lerp(up, b);
        grid_[i].q = nlerp(q[b.i], q[b.i + 1], b.a);
    }

    // 3. Velocity = change in position / time; acceleration = change in
    //    velocity / time ("central differences" across ±kDiffSteps rows).
    auto span = [&](std::size_t i, std::size_t& lo, std::size_t& hi) {
        lo = i >= static_cast<std::size_t>(kDiffSteps) ? i - kDiffSteps : 0;
        hi = std::min(i + kDiffSteps, n - 1);
        return static_cast<double>(hi - lo) * kGridDt;
    };
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t lo, hi;
        const double dt = span(i, lo, hi);
        grid_[i].v_east = (grid_[hi].east - grid_[lo].east) / dt;
        grid_[i].v_north = (grid_[hi].north - grid_[lo].north) / dt;
        grid_[i].v_up = (grid_[hi].up - grid_[lo].up) / dt;
        grid_[i].rate_body = angular_velocity_body(grid_[lo].q, grid_[hi].q, dt);
    }
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t lo, hi;
        const double dt = span(i, lo, hi);
        grid_[i].a_east = (grid_[hi].v_east - grid_[lo].v_east) / dt;
        grid_[i].a_north = (grid_[hi].v_north - grid_[lo].v_north) / dt;
        grid_[i].a_up = (grid_[hi].v_up - grid_[lo].v_up) / dt;
    }

    // 4. Event times. Burnout: the first moment after lift-off where the
    //    accelerometer along the nose reads negative (drag now beats thrust).
    //    Apogee: highest point.
    std::size_t apogee_i = 0;
    for (std::size_t i = 0; i < n; ++i) {
        if (grid_[i].up > grid_[apogee_i].up) apogee_i = i;
    }
    apogee_time_s_ = static_cast<double>(apogee_i) * kGridDt;
    burnout_time_s_ = apogee_time_s_;
    for (std::size_t i = static_cast<std::size_t>(0.5 / kGridDt); i < apogee_i; ++i) {
        if (specific_force_body(grid_[i]).z < 0.0F) {
            burnout_time_s_ = static_cast<double>(i) * kGridDt;
            break;
        }
    }
}

// State at flight time `ft` (0 = launch). Before launch: sitting on the pad.
// After the data ends: lying where it landed.
RocketPyFlight::State RocketPyFlight::state_at(double ft) const {
    if (ft <= 0.0 || ft >= end_time_s_) {
        State s = ft <= 0.0 ? grid_.front() : grid_.back();
        s.v_east = s.v_north = s.v_up = 0.0;
        s.a_east = s.a_north = s.a_up = 0.0;
        s.rate_body = {};
        return s;
    }
    const double pos = ft / kGridDt;
    const std::size_t i = std::min(static_cast<std::size_t>(pos), grid_.size() - 2);
    const double a = pos - static_cast<double>(i);
    const State& s0 = grid_[i];
    const State& s1 = grid_[i + 1];
    auto mix = [a](double x0, double x1) { return x0 + a * (x1 - x0); };

    State s;
    s.east = mix(s0.east, s1.east);
    s.north = mix(s0.north, s1.north);
    s.up = mix(s0.up, s1.up);
    s.v_east = mix(s0.v_east, s1.v_east);
    s.v_north = mix(s0.v_north, s1.v_north);
    s.v_up = mix(s0.v_up, s1.v_up);
    s.a_east = mix(s0.a_east, s1.a_east);
    s.a_north = mix(s0.a_north, s1.a_north);
    s.a_up = mix(s0.a_up, s1.a_up);
    s.q = nlerp(s0.q, s1.q, a);
    s.rate_body = {static_cast<float>(mix(s0.rate_body.x, s1.rate_body.x)),
                   static_cast<float>(mix(s0.rate_body.y, s1.rate_body.y)),
                   static_cast<float>(mix(s0.rate_body.z, s1.rate_body.z))};
    return s;
}

// What an accelerometer feels: acceleration minus gravity ("specific force"),
// rotated from ENU into the body axes (by the inverse of the attitude).
// On the pad this is +9.8 m/s² along "up", i.e. along the nose.
Vec3f RocketPyFlight::specific_force_body(const State& s) const {
    return rotate(conjugate(s.q), s.a_east, s.a_north, s.a_up + kGravity);
}

void RocketPyFlight::step_to(std::uint64_t time_us) {
    time_us_ = time_us;
    const double ft = now_s() - kPadHoldS;  // flight time: 0 at launch
    now_ = state_at(ft);

    if (phase_ == FlightPhase::OnPad && ft >= 0.0) {
        phase_ = FlightPhase::Boost;
        raise_event(FlightEventType::Launch);
    } else if (phase_ == FlightPhase::Boost && ft >= burnout_time_s_) {
        phase_ = FlightPhase::Coast;
        raise_event(FlightEventType::Burnout);
    } else if (phase_ == FlightPhase::Coast && ft >= apogee_time_s_) {
        phase_ = FlightPhase::Descent;
        raise_event(FlightEventType::Apogee);
    } else if (phase_ == FlightPhase::Descent && ft >= end_time_s_) {
        phase_ = FlightPhase::Landed;
        raise_event(FlightEventType::Landed);
    }
}

bool RocketPyFlight::finished() const {
    return now_s() - kPadHoldS >= end_time_s_ + kAfterLandingS;
}

// ---------------------------------------------------------------------------
// Messages
// ---------------------------------------------------------------------------

std::optional<EstimatedState> RocketPyFlight::estimated_state() {
    EstimatedState s{};
    s.time = now();
    s.status = EstimatorStatus::Running;
    s.valid_fields = EstimatedState::Position | EstimatedState::Velocity |
                     EstimatedState::Attitude | EstimatedState::AngularRate |
                     EstimatedState::PositionUncertainty | EstimatedState::VelocityUncertainty |
                     EstimatedState::AttitudeUncertainty;
    s.position = enu_to_geodetic(pad_, now_.east, now_.north, now_.up);
    s.velocity_enu = {static_cast<float>(now_.v_east), static_cast<float>(now_.v_north),
                      static_cast<float>(now_.v_up)};
    s.attitude_body_to_enu = to_contract(now_.q);
    s.angular_velocity_body_radps = now_.rate_body;
    s.position_std_enu_m = {1.0F, 1.0F, 2.0F};
    s.velocity_std_enu_mps = {0.2F, 0.2F, 0.3F};
    s.attitude_std_body_rad = {0.01F, 0.01F, 0.02F};
    return s;
}

std::optional<InertialMeasurement> RocketPyFlight::inertial() {
    return sensors_.inertial(now(), specific_force_body(now_), now_.rate_body);
}

std::optional<RawInertialSample> RocketPyFlight::raw_inertial() {
    return sensors_.raw_inertial(now(), specific_force_body(now_), now_.rate_body);
}

std::optional<BarometerSample> RocketPyFlight::barometer() {
    return sensors_.barometer(now(), pad_msl_m_ + now_.up);
}

std::optional<GnssFix> RocketPyFlight::gnss() {
    const VelocityEnu v{static_cast<float>(now_.v_east), static_cast<float>(now_.v_north),
                        static_cast<float>(now_.v_up)};
    return sensors_.gnss(now(), enu_to_geodetic(pad_, now_.east, now_.north, now_.up), v,
                         phase_ == FlightPhase::Boost);
}

std::optional<SystemStatus> RocketPyFlight::system_status() {
    SystemStatus s{};
    s.time = now();
    s.valid_fields = SystemStatus::BatteryVoltage | SystemStatus::BoardTemperature |
                     SystemStatus::Faults;
    s.flight_phase = phase_;
    s.logging_status = LoggingStatus::Recording;
    s.battery_voltage_v = static_cast<float>(8.2 - 0.0005 * now_s());
    s.board_temperature_c = static_cast<float>(32.0 + 0.01 * now_s());
    s.active_faults = 0;
    return s;
}

}  // namespace replay
