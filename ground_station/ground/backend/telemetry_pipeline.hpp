#pragma once
// telemetry_pipeline.hpp: the backend's main receive loop.
//
//   ByteSource ──bytes──► mavlink_parse_char() ──message──► dedupe events
//                                                       ──► JSON ──► Broadcaster
//
// It runs on its own thread, so slow browsers or the web server never delay
// reading the radio.

#include "broadcaster.hpp"
#include "byte_source.hpp"

#include <hpt/mavlink.h>

#include <atomic>
#include <chrono>
#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>

namespace hpt::ground {

class TelemetryPipeline {
public:
    TelemetryPipeline(ByteSource& source, Broadcaster& broadcaster);

    // Loops until `keep_running` becomes false. `std::atomic` makes it safe for
    // another thread (main) to flip that flag while this loop reads it.
    void run(const std::atomic<bool>& keep_running);

private:
    void handle_message(const mavlink_message_t& msg);
    void track_sequence(std::uint8_t seq);
    bool is_duplicate_event(const mavlink_message_t& msg);
    void print_stats_if_due();

    ByteSource& source_;
    Broadcaster& broadcaster_;

    // Parser state. The parser itself keeps its half-finished packet in a
    // global per-channel buffer; this struct receives its counters.
    mavlink_status_t parse_status_{};

    // Wall-clock time the current batch of bytes arrived (GroundReceiveInfo).
    std::uint64_t current_rx_unix_us_ = 0;

    // (boot_id, event_id) pairs already forwarded. Each event arrives up to 3
    // times; only the first copy goes to the UI.
    std::set<std::pair<std::uint32_t, std::uint32_t>> seen_events_;

    // --- Link statistics (printed every few seconds) -----------------------
    std::optional<std::uint8_t> last_seq_;
    std::optional<std::uint32_t> current_boot_id_;
    std::uint64_t bytes_received_ = 0;
    std::uint64_t messages_ok_ = 0;
    std::uint64_t messages_lost_ = 0;  // estimated from sequence-number gaps
    std::uint64_t duplicate_events_ = 0;
    std::uint64_t json_sent_ = 0;
    std::map<std::string, std::uint64_t> count_by_type_;
    std::chrono::steady_clock::time_point last_stats_ = std::chrono::steady_clock::now();
    std::uint64_t messages_ok_at_last_stats_ = 0;
};

}  // namespace hpt::ground
