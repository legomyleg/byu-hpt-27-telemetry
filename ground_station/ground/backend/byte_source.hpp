#pragma once
// byte_source.hpp: "somewhere bytes come from".
//
// The backend doesn't care whether bytes arrive over UDP, a USB serial port,
// or from a recorded file. Each of those is a class that implements this one
// interface, and the rest of the pipeline only ever talks to a ByteSource.
// Swapping the input then means choosing a different class at startup
// (e.g. --udp 14550 today; --serial /dev/ttyUSB0 or --replay flight.bin later).
//
// In C++, a class with "= 0" (pure virtual) functions is an interface: it
// lists what an object can do without saying how.

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <string>

namespace hpt::ground {

class ByteSource {
public:
    virtual ~ByteSource() = default;

    // Wait up to `timeout` for bytes, copy up to `max_bytes` into `buffer`,
    // and return how many were copied. Returns 0 if nothing arrived in time.
    //
    // The bytes are just whatever showed up: possibly half a MAVLink packet,
    // possibly several. The MAVLink parser sorts that out.
    virtual std::size_t read(std::uint8_t* buffer, std::size_t max_bytes,
                             std::chrono::milliseconds timeout) = 0;

    // Human-readable description for log messages, e.g. "UDP port 14550".
    virtual std::string describe() const = 0;
};

}  // namespace hpt::ground
