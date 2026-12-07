// hpt_backend: the ground-station backend.
//
//   UdpSource ──► TelemetryPipeline ──► Broadcaster ──► every browser on /ws
//   (bytes)       (parse, dedupe,       (WebSocket)
//                  convert to JSON)
//
// Two things run at once:
//   - the telemetry thread: reads bytes and pushes JSON (TelemetryPipeline)
//   - Crow's web server: serves the frontend files and accepts WebSocket
//     connections, on its own worker threads
//
// Usage:
//   hpt_backend [--udp 14550] [--http 8080]
// Then open http://localhost:8080. Stop with Ctrl+C.

#include "broadcaster.hpp"
#include "telemetry_pipeline.hpp"
#include "udp_source.hpp"

#include <crow.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <thread>

namespace {

struct Options {
    unsigned short udp_port = 14550;  // a common MAVLink UDP port
    unsigned short http_port = 8080;
};

Options parse_args(int argc, char** argv) {
    Options o;
    for (int i = 1; i < argc; ++i) {
        const bool has_value = i + 1 < argc;
        if (std::strcmp(argv[i], "--udp") == 0 && has_value) {
            o.udp_port = static_cast<unsigned short>(std::atoi(argv[++i]));
        } else if (std::strcmp(argv[i], "--http") == 0 && has_value) {
            o.http_port = static_cast<unsigned short>(std::atoi(argv[++i]));
        } else {
            std::fprintf(stderr, "Usage: %s [--udp 14550] [--http 8080]\n", argv[0]);
            std::exit(2);
        }
    }
    return o;
}

}  // namespace

int main(int argc, char** argv) {
    std::setvbuf(stdout, nullptr, _IOLBF, 0);  // print each line immediately
    const Options opt = parse_args(argc, argv);

    hpt::ground::Broadcaster broadcaster;
    crow::SimpleApp app;
    app.loglevel(crow::LogLevel::Warning);  // hide Crow's per-request log lines
    const std::string frontend_dir = HPT_FRONTEND_DIR;  // set in CMakeLists.txt

    // --- WebSocket endpoint: ws://<host>:<http_port>/ws ------------------------
    // A WebSocket is a connection the browser opens once and keeps open, so
    // the server can push messages whenever it has new data.
    CROW_WEBSOCKET_ROUTE(app, "/ws")
        .onopen([&broadcaster](crow::websocket::connection& conn) {
            broadcaster.add(&conn);
            std::printf("[backend] UI connected from %s\n", conn.get_remote_ip().c_str());
        })
        .onclose([&broadcaster](crow::websocket::connection& conn, const std::string& reason) {
            broadcaster.remove(&conn);
            std::printf("[backend] UI disconnected (%s)\n", reason.c_str());
        })
        .onmessage([](crow::websocket::connection&, const std::string&, bool) {
            // The UI only listens. Messages from it are ignored for now.
        });

    // --- Static files: the frontend's HTML/JS/CSS ----------------------------
    CROW_ROUTE(app, "/")
    ([frontend_dir](const crow::request&, crow::response& res) {
        res.set_static_file_info_unsafe(frontend_dir + "/index.html");
        res.end();
    });

    CROW_ROUTE(app, "/<path>")
    ([frontend_dir](const crow::request&, crow::response& res, std::string path) {
        // Refuse anything that tries to climb out of the frontend folder.
        if (path.find("..") != std::string::npos) {
            res.code = 404;
        } else {
            res.set_static_file_info_unsafe(frontend_dir + "/" + path);
        }
        res.end();
    });

    // --- Telemetry thread ------------------------------------------------------
    // The UDP socket is opened here, before the thread starts, so a "port
    // already in use" error shows up immediately.
    std::unique_ptr<hpt::ground::UdpSource> source;
    try {
        source = std::make_unique<hpt::ground::UdpSource>(opt.udp_port);
    } catch (const std::exception& e) {
        std::fprintf(stderr,
                     "[backend] can't open UDP port %u: %s\n"
                     "[backend] Is another hpt_backend already running? Stop it (Ctrl+C in its "
                     "terminal) or pick another port with --udp.\n",
                     opt.udp_port, e.what());
        return 1;
    }
    hpt::ground::TelemetryPipeline pipeline(*source, broadcaster);
    std::atomic<bool> keep_running{true};
    std::thread telemetry_thread([&] { pipeline.run(keep_running); });

    std::printf("[backend] serving frontend from %s\n", frontend_dir.c_str());
    std::printf("[backend] open http://localhost:%u\n", opt.http_port);

    // Runs the web server until Ctrl+C. (Crow catches Ctrl+C and returns.)
    // bindaddr 0.0.0.0 = accept connections from other laptops on the LAN too.
    app.bindaddr("0.0.0.0").port(opt.http_port).multithreaded().run();

    // Shut down: tell the telemetry loop to stop, then wait for it to finish
    // (at most one 200 ms read timeout).
    keep_running = false;
    telemetry_thread.join();
    std::printf("[backend] stopped\n");
    return 0;
}
