#pragma once

namespace hpt::data {

struct GeodeticPosition {
    double latitude_deg{};
    double longitude_deg{};
    float height_ellipsoid_m{}; // WGS84; not MSL or terrain height.
};

} // namespace hpt::data
