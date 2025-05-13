#ifndef USER_INTERFACE_H
#define USER_INTERFACE_H

#include "SDL3/SDL.h"
#include "input-handler.h"
#include "image-loader.h"

namespace arrows {
    void draw_arrows(input_handler::InputState input_state, ArrowImages arrow_images);
};

namespace network {
    void draw_network_connection();
}

#endif // USER_INTERFACE_H