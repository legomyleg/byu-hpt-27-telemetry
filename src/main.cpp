#include <CLI/CLI.hpp>
#include <cmath>
#include <string>

constexpr const char* USAGE = R"(Usage:
  hpt_ground [options]

Options:
  --source-type sim|serial  Select the input source.
                            Default: serial.

  --source-dir PATH        Simulation session folder.
                            Required when --source-type is sim.

  --serial-port PATH       Override the serial port from the config file.
                            Serial only. Default: configured port.

  --serial-baud NUMBER     Override the baud rate from the config file.
                            Serial only. Default: configured baud rate.

  --speed NUMBER           Replay speed multiplier; must be greater than zero.
                            Simulation only. Default: 1.0.

  --start-paused           Load the simulation session without starting playback.
                            Simulation only. Default: off.

  --help                   Print this help message and exit.

Examples:
  # Use serial input with the configured port and baud rate.
  hpt_ground

  # Override the configured serial port.
  hpt_ground --serial-port /dev/cu.usbserial-example

  # Replay a simulation session at normal speed.
  hpt_ground --source-type sim --source-dir resources/sim_data/example-flight

  # Load a simulation paused, with playback configured for twice normal speed.
  hpt_ground --source-type sim --source-dir resources/sim_data/example-flight --speed 2 --start-paused
)";

int main(int argc, char** argv) {
    CLI::App app{"BYU HPT Ground Station"};
    app.formatter_fn([](const CLI::App*, std::string, CLI::AppFormatMode) {
        return std::string{USAGE};
    });

    std::string source_type = "serial";
    std::string source_dir;
    std::string serial_port;
    unsigned int serial_baud = 0;
    double speed = 1.0;
    bool start_paused = false;

    app.add_option("--source-type", source_type, "Input source")
        ->check(CLI::IsMember({"sim", "serial"}));

    app.add_option("--source-dir", source_dir, "Simulation session directory")
        ->check(CLI::ExistingDirectory);

    app.add_option("--serial-port", serial_port, "Serial device");

    app.add_option("--serial-baud", serial_baud, "Serial baud rate")
        ->check(CLI::PositiveNumber);

    app.add_option("--speed", speed, "Replay speed multiplier");

    app.add_flag("--start-paused", start_paused, "Start simulation paused");

    app.callback([&]() {
        if (!std::isfinite(speed) || speed <= 0.0) {
            throw CLI::ValidationError("--speed", "Must be greater than zero and finite");
        }
        if (source_type == "sim") {
            if (app.count("--source-dir") == 0) {
                throw CLI::ValidationError("--source-dir", "Required when --source-type is sim");
            }
            if (app.count("--serial-port") > 0 || app.count("--serial-baud") > 0) {
                throw CLI::ValidationError("--serial-port/--serial-baud", "Serial only");
            }
        }
        else {
            if (app.count("--source-dir") > 0 || app.count("--speed") > 0 || app.count("--start-paused") > 0) {
                throw CLI::ValidationError("--source-dir/--speed/--start-paused", "Simulation only");
            }
        }
    });

    CLI11_PARSE(app, argc, argv);
}
