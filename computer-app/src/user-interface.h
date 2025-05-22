#ifndef USER_INTERFACE_H
#define USER_INTERFACE_H

#include "SDL3/SDL.h"
#include "input-handler.h"
#include "image-loader.h"
#include "network/custom-protocol.h"


namespace ui {
    void draw_arrows(input_handler::InputState input_state, ArrowImages arrow_images);

    void draw_network_connection();

    void draw_speed_mode_buttons(int* speed_mode);

    void draw_connection_status(long dbm);

    void draw_radar(UltrasonicSensorData sensor_data);

    void draw_danger_notification();
};

#endif // USER_INTERFACE_H