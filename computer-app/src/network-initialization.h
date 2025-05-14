#ifndef NETWORK_INITIALIZATION_H
#define NETWORK_INITIALIZATION_H

#include "networking.h"

namespace init {

    struct NetworkInitResults {
        SOCKET connected_socket;

    };

    int init_network(std::string ip, uint32_t port);
}

std::expected<SOCKET, net::Error> get_socket(std::string ip, uint32_t port);

std::expected<void, net::Error> get_ret();

#endif // NETWORK_INITIALIZATION_H