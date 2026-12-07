#pragma once
// replay_math.hpp: small math helpers shared by the flight sources.
//
// Nothing here is specific to one data file: unit conversions, turning
// "metres east/north of the pad" into latitude/longitude, the standard
// atmosphere, quaternion basics, and linear interpolation over a table.

#include <hpt/telemetry.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace replay {

using namespace hpt::telemetry;

constexpr double kGravity = 9.80665;  // m/s²
constexpr double kPi = 3.14159265358979323846;
constexpr double kDegToRad = kPi / 180.0;
constexpr double kFeetToM = 0.3048;
constexpr double kAtmToPa = 101325.0;

inline double fahrenheit_to_c(double f) { return (f - 32.0) * 5.0 / 9.0; }

// ---------------------------------------------------------------------------
// Heights: sea level vs. ellipsoid
//
// The data contract wants height above the WGS84 ellipsoid (the smooth
// mathematical Earth shape GPS uses). RocketPy and Blue Raven give height
// above mean sea level. The difference is the "geoid undulation" N:
//     ellipsoid height = sea-level height + N
// N depends on location. Around Spaceport America it's about -23 m, which
// matches the example in the Ground -> UI JSON v1 doc (1371 m MSL -> 1348.0 m).
// Override with --geoid-offset for other sites.
// ---------------------------------------------------------------------------
constexpr double kDefaultGeoidOffsetM = -23.0;

// ---------------------------------------------------------------------------
// Local ENU (East/North/Up metres from the pad) <-> latitude/longitude.
// A "flat Earth" approximation, accurate to well under a metre over the few
// km a rocket drifts: a degree of latitude is a fixed distance; a degree of
// longitude shrinks by cos(latitude).
// ---------------------------------------------------------------------------
constexpr double kEarthRadiusM = 6378137.0;

struct Pad {
    double latitude_deg;
    double longitude_deg;
    double height_ellipsoid_m;
};

inline GeodeticPosition enu_to_geodetic(const Pad& pad, double east_m, double north_m,
                                        double up_m) {
    GeodeticPosition p{};
    p.latitude_deg = pad.latitude_deg + (north_m / kEarthRadiusM) / kDegToRad;
    p.longitude_deg = pad.longitude_deg +
                      (east_m / (kEarthRadiusM * std::cos(pad.latitude_deg * kDegToRad))) / kDegToRad;
    p.height_ellipsoid_m = static_cast<float>(pad.height_ellipsoid_m + up_m);
    return p;
}

inline void geodetic_to_enu(const Pad& pad, double lat_deg, double lon_deg, double& east_m,
                            double& north_m) {
    north_m = (lat_deg - pad.latitude_deg) * kDegToRad * kEarthRadiusM;
    east_m = (lon_deg - pad.longitude_deg) * kDegToRad * kEarthRadiusM *
             std::cos(pad.latitude_deg * kDegToRad);
}

// Standard-atmosphere pressure at a height above sea level (valid to 11 km).
inline double standard_pressure_pa(double altitude_msl_m) {
    return 101325.0 * std::pow(1.0 - 2.25577e-5 * altitude_msl_m, 5.25588);
}

// ---------------------------------------------------------------------------
// Quaternions (w, x, y, z), Hamilton convention, as in the contract.
// A unit quaternion is a compact way to store a 3D rotation. Here it always
// means "body -> ENU": rotate(q, v_body) gives the same vector in ENU.
// ---------------------------------------------------------------------------
struct Quat {
    double w = 1, x = 0, y = 0, z = 0;
};

inline Quat multiply(const Quat& a, const Quat& b) {
    return {a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
            a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
            a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
            a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w};
}

inline Quat conjugate(const Quat& q) { return {q.w, -q.x, -q.y, -q.z}; }

inline Quat normalized(const Quat& q) {
    const double n = std::sqrt(q.w * q.w + q.x * q.x + q.y * q.y + q.z * q.z);
    return {q.w / n, q.x / n, q.y / n, q.z / n};
}

// Rotates vector (x, y, z) by q: q * v * conjugate(q).
inline Vec3f rotate(const Quat& q, double x, double y, double z) {
    const Quat r = multiply(multiply(q, {0, x, y, z}), conjugate(q));
    return {static_cast<float>(r.x), static_cast<float>(r.y), static_cast<float>(r.z)};
}

// Blend between two orientations (normalized linear interpolation). q and -q
// are the same rotation, so flip b if needed to take the short way round.
inline Quat nlerp(const Quat& a, Quat b, double t) {
    if (a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z < 0) b = {-b.w, -b.x, -b.y, -b.z};
    return normalized({a.w + t * (b.w - a.w), a.x + t * (b.x - a.x), a.y + t * (b.y - a.y),
                       a.z + t * (b.z - a.z)});
}

// Body angular velocity from two orientations `dt` seconds apart. The small
// rotation between them, q1⁻¹·q2, has vector part ≈ (rotation angle / 2) × axis.
inline Vec3f angular_velocity_body(const Quat& q1, Quat q2, double dt) {
    if (q1.w * q2.w + q1.x * q2.x + q1.y * q2.y + q1.z * q2.z < 0) q2 = {-q2.w, -q2.x, -q2.y, -q2.z};
    const Quat d = multiply(conjugate(q1), q2);
    return {static_cast<float>(2.0 * d.x / dt), static_cast<float>(2.0 * d.y / dt),
            static_cast<float>(2.0 * d.z / dt)};
}

inline BodyToEnuQuaternion to_contract(const Quat& q) {
    return {static_cast<float>(q.w), static_cast<float>(q.x), static_cast<float>(q.y),
            static_cast<float>(q.z)};
}

// ---------------------------------------------------------------------------
// Table lookup. `times` must be sorted. Returns the position of `t` between
// two rows: row index i and fraction a, so value = v[i] + a * (v[i+1] - v[i]).
// Times before the first row / after the last clamp to the ends.
// ---------------------------------------------------------------------------
struct Bracket {
    std::size_t i;
    double a;
};

inline Bracket bracket(const std::vector<double>& times, double t) {
    if (times.size() < 2 || t <= times.front()) return {0, 0.0};
    if (t >= times.back()) return {times.size() - 2, 1.0};
    const std::size_t hi =
        static_cast<std::size_t>(std::upper_bound(times.begin(), times.end(), t) - times.begin());
    const std::size_t lo = hi - 1;
    return {lo, (t - times[lo]) / (times[hi] - times[lo])};
}

inline double lerp(const std::vector<double>& v, const Bracket& b) {
    return v[b.i] + b.a * (v[b.i + 1] - v[b.i]);
}

// Index of the row whose time is closest to t.
inline std::size_t nearest(const std::vector<double>& times, double t) {
    const Bracket b = bracket(times, t);
    return b.a < 0.5 ? b.i : b.i + 1;
}

}  // namespace replay
