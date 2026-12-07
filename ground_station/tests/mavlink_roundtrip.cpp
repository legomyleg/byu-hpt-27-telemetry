// mavlink_roundtrip.cpp
//
// Sanity check that our generated MAVLink code works end to end, without any
// network involved:
//
//   1. "Rocket side": pack a BarometerSample into a MAVLink message, then
//      serialize it to raw bytes, exactly what would go out over the radio.
//   2. "Ground side": feed those bytes ONE AT A TIME into mavlink_parse_char(),
//      the same way bytes trickle in from a serial port or UDP socket. The
//      parser returns 1 only when it has a complete packet with a valid CRC.
//   3. Decode and check the values match.
//   4. Flip one bit in the bytes and confirm the parser REJECTS the packet.
//      (CRC = cyclic redundancy check: a checksum computed over the packet.
//      If any bit changes in transit, the receiver's checksum won't match.)
//
// Returns 0 on success, 1 on failure, so `ctest` can run it.

#include <hpt/mavlink.h>  // generated from mavlink/message_definitions/hpt.xml
#include <hpt/telemetry.hpp>

#include <cmath>
#include <cstdio>
#include <vector>

namespace {

int failures = 0;

void check(bool ok, const char* what) {
    std::printf("[%s] %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok) ++failures;
}

// Feeds bytes through the MAVLink parser. Returns how many complete,
// CRC-valid messages came out, and stores the last one in `out`.
int parse_bytes(const std::vector<uint8_t>& bytes, mavlink_message_t& out) {
    mavlink_status_t status{};
    int messages = 0;
    for (uint8_t byte : bytes) {
        // MAVLINK_COMM_0 = which "channel" this is. Each input stream gets its
        // own channel so their half-finished packets don't mix together.
        if (mavlink_parse_char(MAVLINK_COMM_0, byte, &out, &status) == 1) {
            ++messages;
        }
    }
    return messages;
}

}  // namespace

int main() {
    using namespace hpt::telemetry;

    // --- 1. Rocket side ----------------------------------------------------
    BarometerSample sample{};
    sample.time = {3, 84'000'000};  // boot 3, 84 s after boot
    sample.sensor_id = 0;
    sample.valid_fields = BarometerSample::Pressure | BarometerSample::Temperature;
    sample.pressure_pa = 86250.0F;
    sample.temperature_c = 31.4F;

    const uint8_t system_id = 1;     // "who is sending": our rocket
    const uint8_t component_id = 1;  // which part of the rocket (flight computer)

    mavlink_message_t msg{};
    mavlink_msg_hpt_barometer_pack(system_id, component_id, &msg,
                                   sample.time.boot_id, sample.time.time_us,
                                   sample.sensor_id, sample.valid_fields,
                                   sample.pressure_pa, sample.temperature_c);

    std::vector<uint8_t> wire(MAVLINK_MAX_PACKET_LEN);
    wire.resize(mavlink_msg_to_send_buffer(wire.data(), &msg));

    std::printf("Packed HPT_BAROMETER into %zu bytes:", wire.size());
    for (uint8_t b : wire) std::printf(" %02X", b);
    std::printf("\n(first byte 0xFD = MAVLink v2 start marker)\n\n");

    // --- 2 & 3. Ground side ------------------------------------------------
    mavlink_message_t rx{};
    check(parse_bytes(wire, rx) == 1, "parser found exactly one valid message");
    check(rx.msgid == MAVLINK_MSG_ID_HPT_BAROMETER, "message ID is 62004 (HPT_BAROMETER)");
    check(rx.sysid == system_id && rx.compid == component_id, "sender IDs survived");

    mavlink_hpt_barometer_t decoded{};
    mavlink_msg_hpt_barometer_decode(&rx, &decoded);
    check(decoded.boot_id == 3, "boot_id matches");
    check(decoded.time_us == 84'000'000ULL, "time_us matches");
    check(decoded.valid_fields == 3, "valid_fields matches");
    check(std::fabs(decoded.pressure_pa - 86250.0F) < 1e-3F, "pressure matches");
    check(std::fabs(decoded.temperature_c - 31.4F) < 1e-5F, "temperature matches");

    // --- 4. Corruption is rejected -----------------------------------------
    std::vector<uint8_t> corrupted = wire;
    corrupted[12] ^= 0x01;  // flip one bit inside the payload
    mavlink_message_t bad{};
    check(parse_bytes(corrupted, bad) == 0, "one flipped bit -> packet rejected by CRC");

    std::printf("\n%s\n", failures == 0 ? "All checks passed." : "Some checks FAILED.");
    return failures == 0 ? 0 : 1;
}
