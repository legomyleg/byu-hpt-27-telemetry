// json_encoder_test.cpp
//
// Checks the backend's MAVLink -> UI JSON conversion against the rules in the
// team's "Ground -> UI JSON Messages v1" doc, without any network:
//   - envelope keys present and correct
//   - fields whose valid bit is OFF come out as null
//   - floats print cleanly (31.4, not 31.399999618530273)
//   - messages the UI doesn't get (HEARTBEAT) produce no JSON

#include "json_encoder.hpp"

#include <hpt/mavlink_pack.hpp>

#include <cstdio>
#include <string>

using namespace hpt::telemetry;
using hpt::ground::Json;
using hpt::ground::to_ui_json;

namespace {

int failures = 0;

void check(bool ok, const char* what) {
    std::printf("[%s] %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok) ++failures;
}

const GroundReceiveInfo kRx{1813500084041000ULL, 42};
const SenderId kSender{};

}  // namespace

int main() {
    mavlink_message_t msg{};

    // --- Barometer: everything valid -------------------------------------------
    {
        BarometerSample b{};
        b.time = {3, 84'000'000};
        b.valid_fields = BarometerSample::Pressure | BarometerSample::Temperature;
        b.pressure_pa = 86250.0F;
        b.temperature_c = 31.4F;
        pack(kSender, msg, b);

        const auto j = to_ui_json(msg, kRx);
        check(j.has_value(), "BAROMETER produces JSON");
        check((*j)["type"] == "BAROMETER" && (*j)["v"] == 1, "type and v envelope keys");
        check((*j)["boot_id"] == 3 && (*j)["time_us"] == 84000000, "boot_id and time_us");
        check((*j)["link_seq"] == 42 && (*j)["ground_rx_unix_us"] == 1813500084041000ULL,
              "link_seq and ground_rx_unix_us from GroundReceiveInfo");
        check(j->dump().find("\"temperature_c\":31.4") != std::string::npos,
              "float prints as 31.4 (no float->double noise)");
        std::printf("       %s\n", j->dump().c_str());
    }

    // --- Barometer: temperature bit OFF -> null ----------------------------------
    {
        BarometerSample b{};
        b.time = {3, 84'100'000};
        b.valid_fields = BarometerSample::Pressure;  // temperature not valid
        b.pressure_pa = 86250.0F;
        b.temperature_c = 0.0F;  // garbage; must NOT reach the UI as 0
        pack(kSender, msg, b);

        const auto j = to_ui_json(msg, kRx);
        check((*j)["pressure_pa"].is_number(), "valid pressure is a number");
        check((*j)["temperature_c"].is_null(), "invalid temperature is null, not 0");
    }

    // --- GNSS 2D fix: no height -> height AND vertical uncertainty null ----------
    {
        GnssFix g{};
        g.time = {3, 85'000'000};
        g.fix_type = GnssFixType::Fix2D;
        g.satellites_used = 7;
        g.valid_fields = GnssFix::HorizontalPosition | GnssFix::PositionUncertainty |
                         GnssFix::SatelliteCount;  // no Height, no Velocity
        g.position = {32.94103529, -106.92203686, 1371.0F};
        g.position_std_enu_m = {1.5F, 1.5F, 3.0F};
        pack(kSender, msg, g);

        const auto j = to_ui_json(msg, kRx);
        check((*j)["position_latitude_deg"] == 32.94103529, "latitude keeps full double precision");
        check((*j)["position_height_ellipsoid_m"].is_null(), "no Height bit -> height null");
        check((*j)["velocity_enu_up_mps"].is_null(), "no Velocity bit -> velocity null");
        check((*j)["position_std_enu_m_x"] == 1.5, "horizontal uncertainty valid");
        check((*j)["position_std_enu_m_z"].is_null(),
              "vertical uncertainty null without Height (needs both bits)");
        check((*j)["satellites_used"] == 7, "satellite count valid");
    }

    // --- Estimator initializing: valid_fields = 0 -> all data null ---------------
    {
        EstimatedState s{};
        s.time = {3, 1'000'000};
        s.status = EstimatorStatus::Initializing;
        s.valid_fields = 0;
        pack_estimated_state(kSender, msg, s);

        const auto j = to_ui_json(msg, kRx);
        check((*j)["type"] == "ESTIMATED_STATE", "ESTIMATED_STATE type");
        check((*j)["status"] == 1, "status sent even when nothing is valid");
        check((*j)["position_latitude_deg"].is_null() && (*j)["attitude_body_to_enu_w"].is_null(),
              "all data fields null when valid_fields = 0");
    }

    // --- Messages that don't go to the UI ----------------------------------------
    {
        pack_heartbeat(kSender, msg);
        check(!to_ui_json(msg, kRx).has_value(), "HEARTBEAT produces no UI JSON");
    }

    std::printf("\n%s\n", failures == 0 ? "All checks passed." : "Some checks FAILED.");
    return failures == 0 ? 0 : 1;
}
