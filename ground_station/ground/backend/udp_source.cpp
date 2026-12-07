#include "udp_source.hpp"

namespace hpt::ground {

UdpSource::UdpSource(unsigned short port)
    : port_(port),
      // Listen on every network interface (0.0.0.0), so data can come from
      // this laptop or from another device on the network.
      socket_(io_, asio::ip::udp::endpoint(asio::ip::udp::v4(), port)) {}

// A "blocking read with a timeout".
//
// Asio's plain blocking receive() waits forever, which would make it
// impossible to shut the program down cleanly while no data is arriving. So
// instead we:
//   1. start an asynchronous receive (asio calls our lambda when data arrives),
//   2. let asio run for at most `timeout`,
//   3. if nothing arrived by then, cancel the receive and report 0 bytes.
// This is the pattern from asio's own "blocking_udp_client" example.
std::size_t UdpSource::read(std::uint8_t* buffer, std::size_t max_bytes,
                            std::chrono::milliseconds timeout) {
    std::size_t received = 0;
    bool done = false;

    socket_.async_receive_from(asio::buffer(buffer, max_bytes), last_sender_,
                               [&](const asio::error_code& ec, std::size_t n) {
                                   done = true;
                                   if (!ec) received = n;
                               });

    io_.restart();
    io_.run_for(timeout);

    if (!done) {
        // Timed out. Cancel, then run once more so asio can finish cleaning
        // up the cancelled receive before `buffer` goes out of scope.
        socket_.cancel();
        io_.restart();
        io_.run();
    }
    return received;
}

std::string UdpSource::describe() const { return "UDP port " + std::to_string(port_); }

}  // namespace hpt::ground
