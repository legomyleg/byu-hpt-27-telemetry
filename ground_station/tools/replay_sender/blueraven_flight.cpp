#include "blueraven_flight.hpp"

#include "csv_table.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace replay {

namespace {

constexpr double kAfterEndS = 10.0;  // keep sending (as "landed") after the log ends

// Barometric vertical speed: altitude change across ±2 s (±100 rows at 50 Hz).
// The barometer is noisy up high; narrower windows (±0.5 s) swing by ±100 m/s
// under the drogue, while ±2 s gives a steady ~37 m/s.
constexpr std::size_t kBaroSpeedHalfWindow = 100;

// Landing detection: altitude changes by less than 1 m across ±2 s.
constexpr std::size_t kLandedHalfWindow = 100;
constexpr double kLandedMaxChangeM = 1.0;

// Time of the first row where a 0/1 flag column turns on, or NaN if never.
double first_set(const std::vector<double>& t, const std::vector<double>& flag) {
    for (std::size_t i = 0; i < flag.size(); ++i) {
        if (flag[i] > 0.5) return t[i];
    }
    return std::nan("");
}

}  // namespace

BlueRavenFlight::BlueRavenFlight(std::uint32_t boot_id, const std::string& data_dir,
                                 double pad_lat_deg, double pad_lon_deg, double geoid_offset_m)
    : FlightSource(boot_id) {
    pad_.latitude_deg = pad_lat_deg;
    pad_.longitude_deg = pad_lon_deg;
    load_highrate(data_dir + "/Primary_highrate.csv");
    load_lowrate(data_dir + "/Primary_lowrate.csv");
    pad_.height_ellipsoid_m += geoid_offset_m;  // load_lowrate set the sea-level part

    // "Boot" at the first sample; stop when either file runs out.
    start_time_s_ = std::min(hr_t_.front(), lr_t_.front());
    end_time_s_ = std::min(hr_t_.back(), lr_t_.back());
}

std::string BlueRavenFlight::description() const {
    const double apogee_m = *std::max_element(lr_altitude_agl_m_.begin(), lr_altitude_agl_m_.end());
    char buf[200];
    std::snprintf(buf, sizeof(buf),
                  "blueraven: real flight log, baro apogee %.0f m above pad, %zu events, %.0f s "
                  "of data (no GPS; pad lat/lon %.5f, %.5f)",
                  apogee_m, events_.size(), end_time_s_ - start_time_s_, pad_.latitude_deg,
                  pad_.longitude_deg);
    return buf;
}

// ---------------------------------------------------------------------------
// Loading
// ---------------------------------------------------------------------------

void BlueRavenFlight::load_highrate(const std::string& path) {
    const CsvTable csv(path);
    hr_t_ = csv.column("Flight_Time_(s)");
    const auto gx = csv.column("Gyro_X"), gy = csv.column("Gyro_Y"), gz = csv.column("Gyro_Z");
    const auto ax = csv.column("Accel_X"), ay = csv.column("Accel_Y"), az = csv.column("Accel_Z");
    const auto q1 = csv.column("Quat_1"), q2 = csv.column("Quat_2");
    const auto q3 = csv.column("Quat_3"), q4 = csv.column("Quat_4");

    for (std::size_t i = 0; i < csv.rows(); ++i) {
        const auto g = static_cast<float>(kGravity);
        const auto d2r = static_cast<float>(kDegToRad);
        // Raw = Blue Raven's own axes. Body = contract axes: (x, y, z) = BR (Y, Z, X).
        const Vec3f accel_raw{static_cast<float>(ax[i]) * g, static_cast<float>(ay[i]) * g,
                              static_cast<float>(az[i]) * g};
        const Vec3f gyro_raw{static_cast<float>(gx[i]) * d2r, static_cast<float>(gy[i]) * d2r,
                             static_cast<float>(gz[i]) * d2r};
        hr_accel_raw_.push_back(accel_raw);
        hr_gyro_raw_.push_back(gyro_raw);
        hr_accel_body_.push_back({accel_raw.y, accel_raw.z, accel_raw.x});
        hr_gyro_body_.push_back({gyro_raw.y, gyro_raw.z, gyro_raw.x});

        // The Blue Raven quaternion (Quat_1 = w) rotates its own axes into its
        // launch frame (X = up). Relabel the axes the same way as above, with
        // launch-frame Y = east and Z = north (our heading assumption), and it
        // becomes the contract's body-to-ENU quaternion:
        //   (w, x, y, z) = (Quat_1, Quat_3, Quat_4, Quat_2)
        // Checked: the tilt it implies matches the Blue Raven's own logged
        // Tilt_Angle to within about 1° throughout the flight.
        hr_attitude_.push_back(normalized({q1[i], q3[i], q4[i], q2[i]}));
    }
}

void BlueRavenFlight::load_lowrate(const std::string& path) {
    const CsvTable csv(path);
    lr_t_ = csv.column("Flight_Time_(s)");
    const auto press_atm = csv.column("Baro_Press_(atm)");
    const auto temp_f = csv.column("Temperature_(F)");
    const auto agl_ft = csv.column("Baro_Altitude_AGL_(feet)");
    const auto asl_ft = csv.column("Baro_Altitude_ASL_(feet)");
    const auto v_up_fps = csv.column("Velocity_Up");
    lr_battery_v_ = csv.column("Batt_Volts");

    double pad_asl_sum = 0.0;
    int pad_rows = 0;
    for (std::size_t i = 0; i < csv.rows(); ++i) {
        lr_pressure_pa_.push_back(press_atm[i] * kAtmToPa);
        lr_temperature_c_.push_back(fahrenheit_to_c(temp_f[i]));
        lr_altitude_agl_m_.push_back(agl_ft[i] * kFeetToM);
        if (lr_t_[i] < 0.0) {  // before liftoff: sitting on the pad
            pad_asl_sum += asl_ft[i] * kFeetToM;
            ++pad_rows;
        }
    }
    pad_.height_ellipsoid_m = pad_rows > 0 ? pad_asl_sum / pad_rows : asl_ft.front() * kFeetToM;

    // --- Events from the Blue Raven's own flags -------------------------------
    const double liftoff = first_set(lr_t_, csv.column("Liftoff"));
    const double burnout = first_set(lr_t_, csv.column("Burnout_Coast"));
    const double apogee = first_set(lr_t_, csv.column("Apogee"));
    const double drogue = first_set(lr_t_, csv.column("Apo_fired"));
    const double main = first_set(lr_t_, csv.column("Main_fired"));

    // --- Vertical speed: inertial before apogee, barometric after ---------------
    const std::size_t n = lr_t_.size();
    for (std::size_t i = 0; i < n; ++i) {
        if (std::isnan(apogee) || lr_t_[i] < apogee) {
            lr_v_up_mps_.push_back(v_up_fps[i] * kFeetToM);
        } else {
            const std::size_t lo = i >= kBaroSpeedHalfWindow ? i - kBaroSpeedHalfWindow : 0;
            const std::size_t hi = std::min(i + kBaroSpeedHalfWindow, n - 1);
            lr_v_up_mps_.push_back((lr_altitude_agl_m_[hi] - lr_altitude_agl_m_[lo]) /
                                   (lr_t_[hi] - lr_t_[lo]));
        }
    }

    // --- Landing: no flag for it, so look for the altitude going flat ---------
    double landed = std::nan("");
    const double descent_start = !std::isnan(main) ? main : apogee;
    if (!std::isnan(descent_start)) {
        for (std::size_t i = kLandedHalfWindow; i + kLandedHalfWindow < n; ++i) {
            if (lr_t_[i] > descent_start &&
                std::fabs(lr_altitude_agl_m_[i + kLandedHalfWindow] -
                          lr_altitude_agl_m_[i - kLandedHalfWindow]) < kLandedMaxChangeM) {
                landed = lr_t_[i];
                break;
            }
        }
    }

    auto add = [this](double t, FlightEventType type, FlightPhase phase_after) {
        if (!std::isnan(t)) events_.push_back({t, type, phase_after});
    };
    add(liftoff, FlightEventType::Launch, FlightPhase::Boost);
    add(burnout, FlightEventType::Burnout, FlightPhase::Coast);
    add(apogee, FlightEventType::Apogee, FlightPhase::Descent);
    add(drogue, FlightEventType::DrogueDeployment, FlightPhase::Descent);
    add(main, FlightEventType::MainDeployment, FlightPhase::Descent);
    add(landed, FlightEventType::Landed, FlightPhase::Landed);
    std::sort(events_.begin(), events_.end(),
              [](const ScheduledEvent& a, const ScheduledEvent& b) {
                  return a.flight_time_s < b.flight_time_s;
              });
}

// ---------------------------------------------------------------------------
// Playback
// ---------------------------------------------------------------------------

void BlueRavenFlight::step_to(std::uint64_t time_us) {
    time_us_ = time_us;
    const double ft = flight_time();
    hr_i_ = nearest(hr_t_, ft);
    lr_i_ = nearest(lr_t_, ft);

    // Raise every event whose time has now passed, stamped with the exact
    // time the Blue Raven logged it.
    while (next_event_ < events_.size() && events_[next_event_].flight_time_s <= ft) {
        const ScheduledEvent& e = events_[next_event_++];
        phase_ = e.phase_after;
        const auto at_us = static_cast<std::uint64_t>((e.flight_time_s - start_time_s_) * 1e6);
        raise_event(e.type, at_us);
    }
}

bool BlueRavenFlight::finished() const { return flight_time() >= end_time_s_ + kAfterEndS; }

double BlueRavenFlight::altitude_agl_m() const { return lr_altitude_agl_m_[lr_i_]; }

double BlueRavenFlight::vertical_speed_mps() const {
    return phase_ == FlightPhase::Landed ? 0.0 : lr_v_up_mps_[lr_i_];
}

// ---------------------------------------------------------------------------
// Messages
// ---------------------------------------------------------------------------

std::optional<EstimatedState> BlueRavenFlight::estimated_state() {
    EstimatedState s{};
    s.time = now();
    // "Degraded": running, but without GPS there's no horizontal position.
    s.status = EstimatorStatus::Degraded;
    s.valid_fields = EstimatedState::Position | EstimatedState::Velocity |
                     EstimatedState::Attitude | EstimatedState::AngularRate |
                     EstimatedState::PositionUncertainty | EstimatedState::VelocityUncertainty |
                     EstimatedState::AttitudeUncertainty;
    // Horizontal held at the pad; height from the barometer.
    s.position = enu_to_geodetic(pad_, 0.0, 0.0, altitude_agl_m());
    s.velocity_enu = {0.0F, 0.0F, static_cast<float>(vertical_speed_mps())};
    s.attitude_body_to_enu = to_contract(hr_attitude_[hr_i_]);
    s.angular_velocity_body_radps = hr_gyro_body_[hr_i_];
    // Honest uncertainties: horizontal position/velocity are really unknown.
    s.position_std_enu_m = {5000.0F, 5000.0F, 10.0F};
    s.velocity_std_enu_mps = {100.0F, 100.0F, 5.0F};
    s.attitude_std_body_rad = {0.05F, 0.05F, 0.05F};
    return s;
}

std::optional<InertialMeasurement> BlueRavenFlight::inertial() {
    InertialMeasurement m{};
    m.time = now();
    m.sensor_id = 0;
    m.valid_fields = InertialMeasurement::SpecificForce | InertialMeasurement::AngularRate;
    m.specific_force_body_mps2 = hr_accel_body_[hr_i_];
    m.angular_rate_radps = hr_gyro_body_[hr_i_];
    // The log doesn't say when the sensors were at their limits, so no
    // saturation bits are set.
    return m;
}

std::optional<RawInertialSample> BlueRavenFlight::raw_inertial() {
    RawInertialSample r{};
    r.time = now();
    r.sensor_id = 0;
    // The Blue Raven log has one accelerometer, so the high-g fields are invalid.
    r.valid_fields = RawInertialSample::StdAccel | RawInertialSample::Gyro;
    r.std_accel_mps2 = hr_accel_raw_[hr_i_];
    r.gyro_radps = hr_gyro_raw_[hr_i_];
    r.preferred_accelerometer = AccelSrc::Std;
    return r;
}

std::optional<BarometerSample> BlueRavenFlight::barometer() {
    BarometerSample b{};
    b.time = now();
    b.sensor_id = 0;
    b.valid_fields = BarometerSample::Pressure | BarometerSample::Temperature;
    b.pressure_pa = static_cast<float>(lr_pressure_pa_[lr_i_]);
    b.temperature_c = static_cast<float>(lr_temperature_c_[lr_i_]);
    return b;
}

std::optional<GnssFix> BlueRavenFlight::gnss() {
    return std::nullopt;  // no GPS in this log
}

std::optional<SystemStatus> BlueRavenFlight::system_status() {
    SystemStatus s{};
    s.time = now();
    s.valid_fields = SystemStatus::BatteryVoltage | SystemStatus::BoardTemperature |
                     SystemStatus::Faults;
    s.flight_phase = phase_;
    s.logging_status = LoggingStatus::Recording;
    s.battery_voltage_v = static_cast<float>(lr_battery_v_[lr_i_]);
    s.board_temperature_c = static_cast<float>(lr_temperature_c_[lr_i_]);
    s.active_faults = 0;
    return s;
}

}  // namespace replay
