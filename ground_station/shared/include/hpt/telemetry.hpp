#pragma once
// hpt/telemetry.hpp
//
// The telemetry data structs, copied from the team's data contract doc
// ("Defining the Data Contract Between Air Unit and Ground Station",
// "Reference" section). The contract is the source of
// truth. If this file and the contract ever disagree, the contract wins.
//
// These structs describe what the data MEANS. They are NOT the radio packet
// layout: MAVLink handles encoding (see mavlink/message_definitions/hpt.xml),
// so we never send raw struct memory. MAVLink also handles message type,
// sender ID, sequence number and CRC, which is why none of those appear here.
//
// Who uses this file:
//   - tools/replay_sender: fills these structs from test data, then packs them
//     into MAVLink (playing the role of the flight computer).
//   - ground/backend: unpacks MAVLink back into these structs, then turns
//     them into JSON for the UI.
//   - Later, the STM32 flight-computer firmware itself.
//
// Conventions:
//   - Body vectors are in the rocket's body axes after mounting correction,
//     using RocketPy's convention (+Z out the nose).
//   - ENU (East/North/Up) vectors are in one fixed frame at the launch site.
//   - valid_fields holds the ValidField bits for that struct. If a bit isn't
//     set, that value isn't usable and must be ignored.
//   - Uncertainty fields are standard deviations, not variances.

#include <cstdint>

namespace hpt::telemetry {

// Every message carries this, so the ground can order samples and detect
// reboots: if boot_id changes, time_us restarted from zero.
struct MessageTime {
    std::uint32_t boot_id{};  // Changes on every flight-computer boot.
    std::uint64_t time_us{};  // Monotonic microseconds since boot.
};

// Bit per axis, used by the *_saturation_axes fields.
namespace AxisMask {
constexpr std::uint8_t X = 0b001;
constexpr std::uint8_t Y = 0b010;
constexpr std::uint8_t Z = 0b100;
}  // namespace AxisMask

// (The contract has this in hpt/data/Vec3.hpp; kept here for now.)
struct Vec3f {
    float x{};
    float y{};
    float z{};
};  // Body or sensor axes per the field's comment.

struct GeodeticPosition {
    double latitude_deg{};
    double longitude_deg{};
    float height_ellipsoid_m{};  // WGS84; not MSL or terrain height.
};

struct VelocityEnu {
    float east_mps{};
    float north_mps{};
    float up_mps{};
};

struct BodyToEnuQuaternion {
    // Unit Hamilton quaternion: v_enu = R(q) * v_body.
    float w{1.0F};
    float x{};
    float y{};
    float z{};
};

enum class AccelSrc : std::uint8_t {
    None = 0,
    Std = 1,
    HighG = 2,
};

// Separate messages/sensor IDs for independently sampled accelerometers.
// A high-g-only sample leaves Gyro unset.
struct RawInertialSample {
    enum ValidField : std::uint8_t {
        StdAccel = 1U << 0,
        HighGAccel = 1U << 1,
        Gyro = 1U << 2,
    };
    MessageTime time{};
    std::uint8_t sensor_id{};
    std::uint8_t valid_fields{};
    // Library readings in each sensor's own axes.
    Vec3f std_accel_mps2{};
    Vec3f high_g_accel_mps2{};
    Vec3f gyro_radps{};
    std::uint8_t std_accel_saturation_axes{};
    std::uint8_t high_g_accel_saturation_axes{};
    std::uint8_t gyro_saturation_axes{};
    AccelSrc preferred_accelerometer{AccelSrc::None};
};

struct InertialMeasurement {
    enum ValidField : std::uint8_t {
        SpecificForce = 1U << 0,
        AngularRate = 1U << 1,
    };
    MessageTime time{};  // Preserve the original collection-cycle timestamp.
    std::uint8_t sensor_id{};
    std::uint8_t valid_fields{};
    // Calibrated readings in rocket-body axes.
    // Acceleration remains specific force; no gravity removal or fusion.
    Vec3f specific_force_body_mps2{};
    Vec3f angular_rate_radps{};
    std::uint8_t specific_force_saturation_axes{};
    std::uint8_t angular_rate_saturation_axes{};
};

struct BarometerSample {
    enum ValidField : std::uint8_t {
        Pressure = 1U << 0,
        Temperature = 1U << 1,
    };
    MessageTime time{};  // Acquisition time.
    std::uint8_t sensor_id{};
    std::uint8_t valid_fields{};
    float pressure_pa{};
    float temperature_c{};
};

// Logged onboard only; never sent over the radio.
struct MagnetometerSample {
    enum ValidField : std::uint8_t {
        MagneticField = 1U << 0,
    };
    MessageTime time{};  // Acquisition time.
    std::uint8_t sensor_id{};
    std::uint8_t valid_fields{};
    Vec3f magnetic_field_body_uT{};
    std::uint8_t saturation_axes{};  // X/Y/Z bits as above.
};

enum class GnssFixType : std::uint8_t {
    Unknown = 0,
    NoFix = 1,
    Fix2D = 2,
    Fix3D = 3,
};

struct GnssFix {
    enum ValidField : std::uint8_t {
        HorizontalPosition = 1U << 0,
        Height = 1U << 1,
        Velocity = 1U << 2,
        PositionUncertainty = 1U << 3,
        VelocityUncertainty = 1U << 4,
        SatelliteCount = 1U << 5,
    };
    MessageTime time{};  // GNSS solution epoch mapped to boot clock.
    std::uint8_t sensor_id{};
    std::uint8_t valid_fields{};
    GnssFixType fix_type{GnssFixType::Unknown};
    std::uint8_t satellites_used{};
    GeodeticPosition position{};
    VelocityEnu velocity_enu{};
    // Components are east/north/up.
    // Ignore vertical position uncertainty without valid Height.
    Vec3f position_std_enu_m{};
    Vec3f velocity_std_enu_mps{};
};

enum class EstimatorStatus : std::uint8_t {
    Unknown = 0,
    Initializing = 1,
    Running = 2,
    Degraded = 3,
    Failed = 4,
};

// One coherent solution at time.time_us. Over the radio this is split into
// HPT_ESTIMATED_STATE (30 Hz) and HPT_ESTIMATE_UNCERTAINTY (5 Hz).
struct EstimatedState {
    enum ValidField : std::uint8_t {
        Position = 1U << 0,
        Velocity = 1U << 1,
        Attitude = 1U << 2,
        AngularRate = 1U << 3,
        PositionUncertainty = 1U << 4,
        VelocityUncertainty = 1U << 5,
        AttitudeUncertainty = 1U << 6,
    };
    MessageTime time{};  // Estimate time.
    std::uint8_t valid_fields{};
    EstimatorStatus status{EstimatorStatus::Unknown};
    GeodeticPosition position{};
    VelocityEnu velocity_enu{};
    BodyToEnuQuaternion attitude_body_to_enu{};
    Vec3f angular_velocity_body_radps{};  // Bias-corrected.
    Vec3f position_std_enu_m{};
    Vec3f velocity_std_enu_mps{};
    Vec3f attitude_std_body_rad{};  // Small-angle body X/Y/Z error.
};

enum class FlightPhase : std::uint8_t {
    Unknown = 0,
    OnPad = 1,
    Boost = 2,
    Coast = 3,
    Descent = 4,
    Landed = 5,
};

enum class LoggingStatus : std::uint8_t {
    Unknown = 0,
    Stopped = 1,
    Recording = 2,
    Failed = 3,
};

enum FaultFlag : std::uint32_t {
    ImuFault = 1U << 0,
    HighGAccelerometerFault = 1U << 1,
    BarometerFault = 1U << 2,
    MagnetometerFault = 1U << 3,
    GnssFault = 1U << 4,
    StorageFault = 1U << 5,
    EstimatorFault = 1U << 6,
    LowBatteryFault = 1U << 7,
};

struct SystemStatus {
    enum ValidField : std::uint8_t {
        BatteryVoltage = 1U << 0,
        BoardTemperature = 1U << 1,
        Faults = 1U << 2,
    };
    MessageTime time{};  // Snapshot time.
    std::uint8_t valid_fields{};
    FlightPhase flight_phase{FlightPhase::Unknown};
    LoggingStatus logging_status{LoggingStatus::Unknown};
    float battery_voltage_v{};
    float board_temperature_c{};
    std::uint32_t active_faults{};  // Combined FaultFlag bits.
};

enum class FlightEventType : std::uint8_t {
    Unknown = 0,
    Launch = 1,
    Burnout = 2,
    Apogee = 3,
    DrogueDeployment = 4,
    MainDeployment = 5,
    Landed = 6,
    FaultRaised = 7,
    FaultCleared = 8,
};

struct FlightEvent {
    MessageTime time{};  // Occurrence time.
    // Unique per boot and sender. Retransmissions preserve ID and time.
    std::uint32_t event_id{};
    FlightEventType event_type{FlightEventType::Unknown};
    // FaultFlag bits for fault events; zero for other event types.
    std::uint32_t affected_faults{};
    // Events report onboard detection, not commands or independent
    // confirmation that a physical deployment occurred.
};

// Ground-side only: never transmitted. Attached by the ground station
// to every decoded message on receipt, for latency and link health.
struct GroundReceiveInfo {
    std::uint64_t ground_rx_unix_us{};  // Ground wall-clock receive time (UTC, µs).
    std::uint8_t link_seq{};            // MAVLink packet sequence number as received.
};

}  // namespace hpt::telemetry
