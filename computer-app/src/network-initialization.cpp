#include "network-initialization.h"
#include "networking.h"

#include <print>

namespace init {
    int init_network(std::string ip, uint32_t port) {
        auto ret = net::initialize_winsock();
        if (!ret) {
            std::println("Failed to setup winsock. Err: {}", net::error::to_string(ret.error()));
            return 1;
        }

        auto socket = net::connect(ip.c_str(), port);
        if (!socket) {
            net::cleanup();
            std::println("Failed to connect to the Wio Terminal. Err: {}", net::error::to_string(socket.error()));
            return 1;
        }

        auto auth_result = net::auth::send_auth();
        if (!auth_result) {
            net::cleanup();
            std::println("Failed to send auth request. Err: {}", net::error::to_string(auth_result.error()));
            return 1;
        }

        auto callback_ret = net::user_input::register_key_event_callback();
        if (!callback_ret) {
            net::cleanup();
            std::println("Failed to register event callback");
            return 1;
        }

        //if (!ret || !socket || !auth_result || !callback_ret) {
        //    return 1;
        //}

        return 0;
    }
}

std::expected<SOCKET, net::Error> get_socket(std::string ip, uint32_t port) {
    auto socket = net::connect(ip.c_str(), port);
    return socket;
}

std::expected<void, net::Error> get_ret() {
    auto ret = net::initialize_winsock();
    return ret;
}