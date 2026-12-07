#include "telemetry_pipeline.hpp"

#include "json_encoder.hpp"

#include <cstdio>
#include <vector>

namespace hpt::ground {

namespace {

constexpr auto kReadTimeout = std::chrono::milliseconds(200);
constexpr auto kStatsInterval = std::chrono::seconds(5);

// Current UTC wall-clock time in microseconds since 1970 (the "Unix epoch").
std::uint64_t now_unix_us() {
    using namespace std::chrono;
    return static_cast<std::uint64_t>(
        duration_cast<microseconds>(system_clock::now().time_since_epoch()).count());
}

const char* message_name(std::uint32_t msgid) {
    switch (msgid) {
        case MAVLINK_MSG_ID_HEARTBEAT: return "HEARTBEAT";
        case MAVLINK_MSG_ID_HPT_ESTIMATED_STATE: return "ESTIMATED_STATE";
        case MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY: return "ESTIMATE_UNCERTAINTY";
        case MAVLINK_MSG_ID_HPT_RAW_INERTIAL: return "RAW_INERTIAL";
        case MAVLINK_MSG_ID_HPT_INERTIAL: return "INERTIAL";
        case MAVLINK_MSG_ID_HPT_BAROMETER: return "BAROMETER";
        case MAVLINK_MSG_ID_HPT_MAGNETOMETER: return "MAGNETOMETER";
        case MAVLINK_MSG_ID_HPT_GNSS_FIX: return "GNSS_FIX";
        case MAVLINK_MSG_ID_HPT_SYSTEM_STATUS: return "SYSTEM_STATUS";
        case MAVLINK_MSG_ID_HPT_FLIGHT_EVENT: return "FLIGHT_EVENT";
        default: return "OTHER";
    }
}

}  // namespace

TelemetryPipeline::TelemetryPipeline(ByteSource& source, Broadcaster& broadcaster)
    : source_(source), broadcaster_(broadcaster) {}

void TelemetryPipeline::run(const std::atomic<bool>& keep_running) {
    std::printf("[backend] listening for MAVLink on %s\n", source_.describe().c_str());

    // 64 KB: big enough for the largest possible UDP datagram.
    std::vector<std::uint8_t> buffer(65536);
    mavlink_message_t msg{};

    while (keep_running) {
        // 1. Wait (up to 200 ms) for bytes. Returning every 200 ms even with
        //    no data lets us notice keep_running == false and shut down.
        const std::size_t n = source_.read(buffer.data(), buffer.size(), kReadTimeout);
        bytes_received_ += n;
        const std::uint64_t rx_time_us = now_unix_us();

        // 2. Feed every byte to the parser. It returns 1 each time it has
        //    completed a packet whose CRC checks out. Corrupted packets are
        //    silently dropped, and it re-syncs on the next 0xFD start byte.
        for (std::size_t i = 0; i < n; ++i) {
            if (mavlink_parse_char(MAVLINK_COMM_0, buffer[i], &msg, &parse_status_) == 1) {
                current_rx_unix_us_ = rx_time_us;
                handle_message(msg);
            }
        }

        print_stats_if_due();
    }
}

// boot_id of an HPT message (every one carries it), or nothing for others
// such as HEARTBEAT.
static std::optional<std::uint32_t> boot_id_of(const mavlink_message_t& msg) {
    switch (msg.msgid) {
        case MAVLINK_MSG_ID_HPT_ESTIMATED_STATE: return mavlink_msg_hpt_estimated_state_get_boot_id(&msg);
        case MAVLINK_MSG_ID_HPT_ESTIMATE_UNCERTAINTY: return mavlink_msg_hpt_estimate_uncertainty_get_boot_id(&msg);
        case MAVLINK_MSG_ID_HPT_RAW_INERTIAL: return mavlink_msg_hpt_raw_inertial_get_boot_id(&msg);
        case MAVLINK_MSG_ID_HPT_INERTIAL: return mavlink_msg_hpt_inertial_get_boot_id(&msg);
        case MAVLINK_MSG_ID_HPT_BAROMETER: return mavlink_msg_hpt_barometer_get_boot_id(&msg);
        case MAVLINK_MSG_ID_HPT_MAGNETOMETER: return mavlink_msg_hpt_magnetometer_get_boot_id(&msg);
        case MAVLINK_MSG_ID_HPT_GNSS_FIX: return mavlink_msg_hpt_gnss_fix_get_boot_id(&msg);
        case MAVLINK_MSG_ID_HPT_SYSTEM_STATUS: return mavlink_msg_hpt_system_status_get_boot_id(&msg);
        case MAVLINK_MSG_ID_HPT_FLIGHT_EVENT: return mavlink_msg_hpt_flight_event_get_boot_id(&msg);
        default: return std::nullopt;
    }
}

void TelemetryPipeline::handle_message(const mavlink_message_t& msg) {
    ++messages_ok_;
    ++count_by_type_[message_name(msg.msgid)];

    // A new boot_id means the flight computer rebooted. Its sequence counter
    // restarts at 0, so forget the old number instead of counting the jump
    // as lost packets.
    const std::optional<std::uint32_t> boot_id = boot_id_of(msg);
    if (boot_id && boot_id != current_boot_id_) {
        if (current_boot_id_) {
            std::printf("[backend] flight computer rebooted: boot_id %u -> %u\n", *current_boot_id_,
                        *boot_id);
        } else {
            std::printf("[backend] receiving boot_id %u\n", *boot_id);
        }
        current_boot_id_ = boot_id;
        last_seq_.reset();
    }
    track_sequence(msg.seq);

    // Each FLIGHT_EVENT comes 3 times; forward only the first.
    if (msg.msgid == MAVLINK_MSG_ID_HPT_FLIGHT_EVENT && is_duplicate_event(msg)) {
        ++duplicate_events_;
        return;
    }

    // GroundReceiveInfo: added here on the ground, never sent by the rocket.
    telemetry::GroundReceiveInfo rx{};
    rx.ground_rx_unix_us = current_rx_unix_us_;
    rx.link_seq = msg.seq;

    std::optional<Json> json = to_ui_json(msg, rx);
    if (!json) return;  // e.g. HEARTBEAT: received, but not sent to the UI

    broadcaster_.send_to_all(json->dump());
    ++json_sent_;
}

// Packet-loss estimate. The rocket numbers its packets 0, 1, 2, ... 255, 0, 1...
// (8 bits, so it wraps around). If we expected 41 and got 44, then 42 and 43
// were lost (or arrived corrupted and failed their CRC).
//
// A flight-computer reboot restarts the count at 0; handle_message() resets
// the tracking when boot_id changes so that isn't counted as loss.
void TelemetryPipeline::track_sequence(std::uint8_t seq) {
    if (last_seq_) {
        const std::uint8_t expected = static_cast<std::uint8_t>(*last_seq_ + 1);
        // uint8_t arithmetic wraps, so this is right even across 255 -> 0.
        const std::uint8_t gap = static_cast<std::uint8_t>(seq - expected);
        messages_lost_ += gap;
    }
    last_seq_ = seq;
}

bool TelemetryPipeline::is_duplicate_event(const mavlink_message_t& msg) {
    mavlink_hpt_flight_event_t e{};
    mavlink_msg_hpt_flight_event_decode(&msg, &e);
    // insert() returns {position, inserted?}. inserted == false means we had
    // already seen this (boot_id, event_id).
    const bool inserted = seen_events_.insert({e.boot_id, e.event_id}).second;
    return !inserted;
}

void TelemetryPipeline::print_stats_if_due() {
    const auto now = std::chrono::steady_clock::now();
    if (now - last_stats_ < kStatsInterval) return;
    last_stats_ = now;
    if (messages_ok_ == messages_ok_at_last_stats_) return;  // nothing new; stay quiet
    messages_ok_at_last_stats_ = messages_ok_;

    const std::uint64_t expected = messages_ok_ + messages_lost_;
    const double loss_pct = expected ? 100.0 * static_cast<double>(messages_lost_) / expected : 0.0;

    std::printf("[backend] %llu bytes, %llu msgs ok, %llu lost (%.1f%%), %llu dup events dropped, "
                "%llu JSON sent, %zu UI client(s)\n",
                static_cast<unsigned long long>(bytes_received_),
                static_cast<unsigned long long>(messages_ok_),
                static_cast<unsigned long long>(messages_lost_), loss_pct,
                static_cast<unsigned long long>(duplicate_events_),
                static_cast<unsigned long long>(json_sent_), broadcaster_.count());
    std::printf("[backend]   by type:");
    for (const auto& [type, count] : count_by_type_) {
        std::printf(" %s=%llu", type.c_str(), static_cast<unsigned long long>(count));
    }
    std::printf("\n");
}

}  // namespace hpt::ground
