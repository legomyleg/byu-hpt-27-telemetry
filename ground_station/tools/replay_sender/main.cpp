// hpt_replay_sender: the "fake rocket".
//
// Plays the role of the STM32 flight computer + HM30 radio: it gets
// data-contract structs from a flight source, packs them into MAVLink, and
// sends the bytes over UDP to the backend at the rates the data contract
// specifies.
//
// Usage:
//   hpt_replay_sender [--flight fake|rocketpy|blueraven] [--speed 1] [--loop] ...
//   hpt_replay_sender --help     (all options)

#include "blueraven_flight.hpp"
#include "fake_flight.hpp"
#include "flight_source.hpp"
#include "rocketpy_flight.hpp"

#include <asio.hpp>
#include <hpt/mavlink_pack.hpp>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <memory>
#include <random>
#include <string>
#include <thread>
#include <vector>

using namespace hpt::telemetry;

namespace {

// ---------------------------------------------------------------------------
// Scheduling
//
// Everything runs off one 30 Hz "tick". Every rate in the data contract
// divides evenly into 30 Hz, so slower messages just go out every Nth tick:
//
//   30 Hz  every tick       ESTIMATED_STATE, INERTIAL, RAW_INERTIAL
//   10 Hz  every 3rd tick   BAROMETER
//    5 Hz  every 6th tick   GNSS_FIX, ESTIMATE_UNCERTAINTY
//    2 Hz  every 15th tick  SYSTEM_STATUS
//    1 Hz  every 30th tick  HEARTBEAT
//   events: on the tick they happen + the next 2 ticks (3 copies in total)
//
// If the flight source doesn't have a reading (e.g. no GPS in the Blue Raven
// log), that message is simply skipped.
// ---------------------------------------------------------------------------
constexpr int kTickHz = 30;
constexpr int kEventCopies = 3;

// Default pad for flights whose data has no location (Blue Raven).
// PLACEHOLDER: Spaceport America. Replace with the real launch site.
constexpr double kDefaultPadLat = 32.94103529050622;
constexpr double kDefaultPadLon = -106.92203686488024;

const char* const kUsage = R"(Usage: hpt_replay_sender [options]

Which flight to play:
  --flight NAME        fake       made-up flight, no data files needed (default)
                       rocketpy   RocketPy simulation (repo's tests/fixtures/trajectories/)
                       blueraven  real Blue Raven flight log (test_data/*.csv)

Playback:
  --speed N            play N times faster than real time (default 1)
  --loop               after the flight ends, "reboot" (new boot_id) and replay

Where to send:
  --host ADDR          backend address (default 127.0.0.1)
  --port N             backend UDP port (default 14550)

Data and location:
  --data-dir DIR       folder with the Blue Raven CSVs (default: test_data/)
  --trajectory FILE    RocketPy geodetic JSON (default: the repo's
                       tests/fixtures/trajectories/escalante_spaceport_geodetic.json)
  --pad-lat DEG        launch site latitude for blueraven (default: placeholder)
  --pad-lon DEG        launch site longitude for blueraven (default: placeholder)
  --geoid-offset M     ellipsoid minus sea-level height at the site (default -23,
                       correct for Spaceport America)
)";

struct Options {
    std::string flight = "fake";
    std::string host = "127.0.0.1";
    unsigned short port = 14550;
    double speed = 1.0;
    bool loop = false;
    std::string data_dir = HPT_TEST_DATA_DIR;       // set in CMakeLists.txt
    std::string trajectory = HPT_TRAJECTORY_FILE;   // set in CMakeLists.txt
    double pad_lat = kDefaultPadLat;
    double pad_lon = kDefaultPadLon;
    double geoid_offset = replay::kDefaultGeoidOffsetM;
};

[[noreturn]] void usage_error(const char* message) {
    if (message) std::fprintf(stderr, "Error: %s\n\n", message);
    std::fputs(kUsage, stderr);
    std::exit(2);
}

Options parse_args(int argc, char** argv) {
    Options o;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        // Options that take a value read the next argument.
        auto value = [&]() -> const char* {
            if (i + 1 >= argc) usage_error((arg + " needs a value").c_str());
            return argv[++i];
        };
        if (arg == "--flight") o.flight = value();
        else if (arg == "--host") o.host = value();
        else if (arg == "--port") o.port = static_cast<unsigned short>(std::atoi(value()));
        else if (arg == "--speed") o.speed = std::atof(value());
        else if (arg == "--loop") o.loop = true;
        else if (arg == "--data-dir") o.data_dir = value();
        else if (arg == "--trajectory") o.trajectory = value();
        else if (arg == "--pad-lat") o.pad_lat = std::atof(value());
        else if (arg == "--pad-lon") o.pad_lon = std::atof(value());
        else if (arg == "--geoid-offset") o.geoid_offset = std::atof(value());
        else if (arg == "--help" || arg == "-h") usage_error(nullptr);
        else usage_error(("unknown option " + arg).c_str());
    }
    if (o.speed <= 0.0) o.speed = 1.0;
    if (o.flight != "fake" && o.flight != "rocketpy" && o.flight != "blueraven") {
        usage_error(("unknown flight '" + o.flight + "'").c_str());
    }
    return o;
}

// Creates the flight source chosen with --flight.
std::unique_ptr<replay::FlightSource> make_flight(const Options& o, std::uint32_t boot_id) {
    if (o.flight == "rocketpy") {
        return std::make_unique<replay::RocketPyFlight>(
            boot_id, o.trajectory, o.geoid_offset);
    }
    if (o.flight == "blueraven") {
        return std::make_unique<replay::BlueRavenFlight>(boot_id, o.data_dir, o.pad_lat,
                                                         o.pad_lon, o.geoid_offset);
    }
    return std::make_unique<replay::FakeFlight>(boot_id, o.geoid_offset);
}

const char* phase_name(FlightPhase p) {
    switch (p) {
        case FlightPhase::OnPad: return "OnPad";
        case FlightPhase::Boost: return "Boost";
        case FlightPhase::Coast: return "Coast";
        case FlightPhase::Descent: return "Descent";
        case FlightPhase::Landed: return "Landed";
        default: return "Unknown";
    }
}

const char* event_name(FlightEventType e) {
    switch (e) {
        case FlightEventType::Launch: return "LAUNCH";
        case FlightEventType::Burnout: return "BURNOUT";
        case FlightEventType::Apogee: return "APOGEE";
        case FlightEventType::DrogueDeployment: return "DROGUE";
        case FlightEventType::MainDeployment: return "MAIN";
        case FlightEventType::Landed: return "LANDED";
        case FlightEventType::FaultRaised: return "FAULT_RAISED";
        case FlightEventType::FaultCleared: return "FAULT_CLEARED";
        default: return "UNKNOWN";
    }
}

// Collects the packets for one tick into a single byte buffer. They get sent
// as ONE UDP datagram, so the backend sees several packets glued together,
// just like a real serial link delivers them.
class PacketBatch {
public:
    void add(const mavlink_message_t& msg) {
        uint8_t buf[MAVLINK_MAX_PACKET_LEN];
        const uint16_t len = mavlink_msg_to_send_buffer(buf, &msg);
        bytes_.insert(bytes_.end(), buf, buf + len);
        ++count_;
    }
    const std::vector<uint8_t>& bytes() const { return bytes_; }
    int count() const { return count_; }
    void clear() { bytes_.clear(); count_ = 0; }

private:
    std::vector<uint8_t> bytes_;
    int count_ = 0;
};

// Event copy still waiting to be (re)sent.
struct PendingEvent {
    FlightEvent event;
    int copies_left;
};

// Plays one complete flight from "boot" to the end of the data.
void fly_once(replay::FlightSource& flight, std::uint32_t boot_id, const Options& opt,
              asio::ip::udp::socket& socket, const asio::ip::udp::endpoint& dest) {
    const SenderId me{};
    std::vector<PendingEvent> pending_events;
    PacketBatch batch;
    mavlink_message_t msg{};

    // A real reboot restarts the MAVLink sequence counter at 0 too.
    mavlink_get_channel_status(MAVLINK_COMM_0)->current_tx_seq = 0;

    std::printf("[sender] boot_id %u: %s\n", boot_id, flight.description().c_str());
    std::printf("[sender] playing at x%.1f speed\n", opt.speed);

    const auto tick_period = std::chrono::duration<double>(1.0 / kTickHz / opt.speed);
    const auto start = std::chrono::steady_clock::now();
    FlightPhase last_phase = flight.phase();

    for (std::uint64_t tick = 0; !flight.finished(); ++tick) {
        // Integer math so timestamps never drift: tick 30 is exactly 1 s.
        const std::uint64_t time_us = tick * 1'000'000ULL / kTickHz;
        flight.step_to(time_us);
        batch.clear();

        // New events join the queue, then go out on 3 consecutive ticks.
        for (const FlightEvent& e : flight.take_new_events()) {
            std::printf("[sender] T=%7.2f s  EVENT %-8s (id %u)  alt %.0f m\n",
                        e.time.time_us / 1e6, event_name(e.event_type), e.event_id,
                        flight.altitude_agl_m());
            pending_events.push_back({e, kEventCopies});
        }
        for (PendingEvent& p : pending_events) {
            pack(me, msg, p.event);
            batch.add(msg);
            --p.copies_left;
        }
        // Remove the ones that have been sent 3 times.
        pending_events.erase(std::remove_if(pending_events.begin(), pending_events.end(),
                                            [](const PendingEvent& p) { return p.copies_left <= 0; }),
                             pending_events.end());

        // 30 Hz. `if (auto x = ...)` runs only when the source has a reading.
        const std::optional<EstimatedState> state = flight.estimated_state();
        if (state) {
            pack_estimated_state(me, msg, *state);
            batch.add(msg);
        }
        if (auto m = flight.inertial()) {
            pack(me, msg, *m);
            batch.add(msg);
        }
        if (auto m = flight.raw_inertial()) {
            pack(me, msg, *m);
            batch.add(msg);
        }

        if (tick % 3 == 0) {  // 10 Hz
            if (auto m = flight.barometer()) {
                pack(me, msg, *m);
                batch.add(msg);
            }
        }
        if (tick % 6 == 0) {  // 5 Hz
            if (auto m = flight.gnss()) {
                pack(me, msg, *m);
                batch.add(msg);
            }
            if (state) {
                pack_estimate_uncertainty(me, msg, *state);
                batch.add(msg);
            }
        }
        if (tick % 15 == 0) {  // 2 Hz
            if (auto m = flight.system_status()) {
                pack(me, msg, *m);
                batch.add(msg);
            }
        }
        if (tick % 30 == 0) {  // 1 Hz
            pack_heartbeat(me, msg);
            batch.add(msg);
        }

        // Send. UDP is "fire and forget": if nobody is listening the bytes
        // are simply lost, which is fine (and realistic for a radio).
        asio::error_code ec;
        socket.send_to(asio::buffer(batch.bytes()), dest, 0, ec);

        if (flight.phase() != last_phase) {
            std::printf("[sender] T=%7.2f s  phase -> %s\n", time_us / 1e6,
                        phase_name(flight.phase()));
            last_phase = flight.phase();
        }
        if (tick % (kTickHz * 10) == 0) {  // progress line every 10 s of flight time
            std::printf("[sender] T=%7.2f s  %-7s alt %8.1f m  v_up %7.1f m/s%s\n",
                        time_us / 1e6, phase_name(flight.phase()), flight.altitude_agl_m(),
                        flight.vertical_speed_mps(), ec ? "  [send error]" : "");
        }

        // Wait until the NEXT tick's start time. Sleeping until an absolute
        // time (instead of "sleep 33 ms") means small delays don't pile up.
        // The firmware's vTaskDelayUntil() works the same way.
        std::this_thread::sleep_until(
            start + std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                        tick_period * static_cast<double>(tick + 1)));
    }

    std::printf("[sender] boot_id %u: flight finished\n", boot_id);
}

}  // namespace

int main(int argc, char** argv) {
    std::setvbuf(stdout, nullptr, _IOLBF, 0);  // print each line immediately
    const Options opt = parse_args(argc, argv);

    // Set up a UDP socket. No connection step: each send names its destination.
    asio::io_context io;
    asio::ip::udp::socket socket(io);
    socket.open(asio::ip::udp::v4());
    const asio::ip::udp::endpoint dest(asio::ip::make_address(opt.host), opt.port);
    std::printf("[sender] sending MAVLink over UDP to %s:%u\n", opt.host.c_str(), opt.port);

    // boot_id: random, so every run looks like a fresh flight-computer boot.
    std::uint32_t boot_id = std::random_device{}();
    do {
        std::unique_ptr<replay::FlightSource> flight;
        try {
            flight = make_flight(opt, boot_id);
        } catch (const std::exception& e) {
            std::fprintf(stderr, "[sender] could not load flight '%s': %s\n", opt.flight.c_str(),
                         e.what());
            return 1;
        }
        fly_once(*flight, boot_id, opt, socket, dest);
        ++boot_id;  // "reboot"
    } while (opt.loop);
    return 0;
}
