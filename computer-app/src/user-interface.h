#ifndef USER_INTERFACE_H
#define USER_INTERFACE_H

#include "SDL3/SDL.h"
#include "input-handler.h"
#include "image-loader.h"

namespace ui {
    void draw_arrows(input_handler::InputState input_state, ArrowImages arrow_images);

    void draw_network_connection();

    void draw_speed_mode_buttons(int* speed_mode);

    void draw_connection_status(long dbm);
};

#endif // USER_INTERFACE_H