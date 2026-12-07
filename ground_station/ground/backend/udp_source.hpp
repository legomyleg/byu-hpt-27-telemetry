#pragma once
// udp_source.hpp: a ByteSource that listens on a UDP port.
//
// UDP sends "datagrams": independent chunks of bytes, with no connection and
// no delivery guarantee. Today the replay sender sends to this port; later the
// HM30 ground unit's Ethernet output can too.

#include "byte_source.hpp"

#include <asio.hpp>

namespace hpt::ground {

class UdpSource : public ByteSource {
public:
    explicit UdpSource(unsigned short port);

    std::size_t read(std::uint8_t* buffer, std::size_t max_bytes,
                     std::chrono::milliseconds timeout) override;
    std::string describe() const override;

private:
    unsigned short port_;
    asio::io_context io_;
    asio::ip::udp::socket socket_;
    asio::ip::udp::endpoint last_sender_;  // filled in by each receive
};

}  // namespace hpt::ground
