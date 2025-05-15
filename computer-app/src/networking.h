#ifndef NETWORKING_H
#define NETWORKING_H

#include <network/custom-protocol.h>
#include "input-handler.h"

#include <expected>
#include <stdint.h>
#include <string>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <sys/socket.h>
#endif

// Windows already defines SOCKET
#ifndef _WIN32
#define SOCKET int
#endif

namespace net {
    enum class Error {
        InvalidInput,
        InvalidSocket,
        InvalidPacketType,
        SystemError,
        PartialRead,
        FailedAuth,
        NoAvailableData,
        CallbackOccupied,
        Unknown,
    };

    // Only necessary for Windows, called either way
    std::expected<void, net::Error> initialize_winsock();

    // Sets up a socket and sockaddr 
    std::expected<SOCKET, Error> connect(const char *server_ip, uint16_t port);

    namespace error {
        // Converts an error to a readable string
        std::string to_string(const Error& error);
    }
    
    // Cleans up network resources, important to call before shutdown 
    void cleanup();

    namespace auth {
        bool is_authenticated();
        void set_unauthenticated();
        std::expected<void, Error> send_auth();
        std::expected<void, Error> send_auth(SOCKET socket);
    }

    namespace user_input {
        void send_input_state(const input_handler::InputState& state);

        void send_speed_mode_state(const int state);

        std::expected<void, Error> register_key_event_callback();

        bool should_retransmit_input();
    }

    namespace heartbeat {
        void send_heartbeat();
    }
    namespace latency {
        int get_avg_input_latency();
    }

    namespace packet_handling {
        std::expected<void, Error> process_packets(SOCKET socket);
    }
}

#endif // NETWORKING_H