#ifndef NETWORK_INITIALIZATION_H
#define NETWORK_INITIALIZATION_H

#include "networking.h"

namespace init {
    // Initializes a network connection and returns a socket if everything passed
    std::expected<SOCKET, std::string> init_network(std::string ip, uint32_t port);
}

#endif // NETWORK_INITIALIZATION_H
