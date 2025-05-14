#include "network-initialization.h"
#include "networking.h"

#include <print>

namespace init {
    std::expected<SOCKET, std::string> init_network(std::string ip, uint32_t port) {
        auto ret = net::initialize_winsock();
        if (!ret) {
            return std::unexpected(
                    std::format("Failed to setup winsock. Err: {}", net::error::to_string(ret.error()))
                    );
        }

        auto socket = net::connect(ip.c_str(), port);
        if (!socket) {
            net::cleanup();
            return std::unexpected(
                    std::format("Failed to connect to the Wio Terminal. Err: {}", net::error::to_string(socket.error()))
                    );
        }

        auto auth_result = net::auth::send_auth();
        if (!auth_result) {
            net::cleanup();
            return std::unexpected(
                   std::format("Failed to send auth request. Err: {}", net::error::to_string(auth_result.error()))
                   );
        }

        auto callback_ret = net::user_input::register_key_event_callback();
        if (!callback_ret) {
            net::cleanup();
            return std::unexpected("Failed to register event callback");
        }

        return socket.value();
    }
}
