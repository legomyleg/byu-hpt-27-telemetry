#pragma once
// broadcaster.hpp: keeps track of connected browsers and sends text to all.
//
// Two different threads touch the client list:
//   - Crow's web-server threads add/remove clients as browsers connect and
//     disconnect.
//   - Our telemetry thread sends every JSON message to all clients.
// A mutex ("mutual exclusion" lock) makes them take turns. Whoever holds the
// lock is the only one allowed to touch the list; the other waits a moment.
// Without it, a browser disconnecting mid-broadcast could corrupt the list
// and crash the backend.
//
// Why holding the lock while sending is OK: Crow's send_text() doesn't wait
// for the network. It just queues the message for Crow's own threads and
// returns immediately, so the lock is only held for a moment. Crow also always
// calls our remove() (its onclose handler) BEFORE it deletes a connection, and
// remove() needs this same lock. So a connection can never be deleted while
// we're in the middle of sending to it.

#include <crow.h>

#include <cstddef>
#include <mutex>
#include <string>
#include <unordered_set>

namespace hpt::ground {

class Broadcaster {
public:
    void add(crow::websocket::connection* conn) {
        std::lock_guard<std::mutex> lock(mutex_);  // locked until end of scope
        clients_.insert(conn);
    }

    void remove(crow::websocket::connection* conn) {
        std::lock_guard<std::mutex> lock(mutex_);
        clients_.erase(conn);
    }

    void send_to_all(const std::string& text) {
        std::lock_guard<std::mutex> lock(mutex_);
        for (crow::websocket::connection* conn : clients_) {
            conn->send_text(text);
        }
    }

    std::size_t count() {
        std::lock_guard<std::mutex> lock(mutex_);
        return clients_.size();
    }

private:
    std::mutex mutex_;
    std::unordered_set<crow::websocket::connection*> clients_;
};

}  // namespace hpt::ground
