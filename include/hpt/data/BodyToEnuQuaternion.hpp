#pragma once

namespace hpt::data {

struct BodyToEnuQuaternion {
    // Unit Hamilton quaternion: v_enu = R(q) * v_body.
    float w{1.0F};
    float x{};
    float y{};
    float z{};
};

} // namespace hpt::data
