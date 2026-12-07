#pragma once
// json_encoder.hpp: decoded MAVLink message -> Ground->UI JSON (v1).
//
// The JSON shapes are defined in the team's "Ground -> UI JSON Messages v1" doc.
// Summary:
//   - One flat JSON object per message (nested fields joined with "_").
//   - Every object starts with the envelope:
//       type, v, boot_id, time_us, link_seq, ground_rx_unix_us
//   - If a field's valid bit is OFF, the field is sent as null.
//     valid_fields itself is still sent.
//   - Enums and bitmasks are plain integers.

#include <hpt/mavlink.h>
#include <hpt/telemetry.hpp>

#include <nlohmann/json.hpp>

#include <optional>

namespace hpt::ground {

// ordered_json keeps keys in the order we insert them, so the envelope stays
// at the top when you read the JSON. (Plain nlohmann::json sorts them A-Z.)
using Json = nlohmann::ordered_json;

// Returns the UI JSON for `msg`, or nothing if the UI doesn't receive this
// message type. That covers HEARTBEAT, ESTIMATE_UNCERTAINTY (not in v1 yet),
// MAGNETOMETER (never sent down), and anything unknown.
std::optional<Json> to_ui_json(const mavlink_message_t& msg,
                               const telemetry::GroundReceiveInfo& rx);

}  // namespace hpt::ground
