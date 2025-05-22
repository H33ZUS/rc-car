#include "data-bridge.h"
#include "heartbeat.h"
#include "network-initialization.h"
#include "timer.h"
#include "user-interface.h"
#include "window.h"

#include "imgui.h"
#include <cstdint>
#include <cstdlib>
#include <print>
#include <cmath>

#include "heartbeat.h"
#include "stability-check.h"

// Main code
int main(int argc, char** argv) {

    if (argc != 3) { // Number of arguments
        std::println("usage: carui [ip] [port]");
        return 1;
    }

    std::string ip = argv[1];
    uint32_t port = atoi(argv[2]);

    // Initialize SDL and Imgui
    window::init();

    // Retrieve the io for use in the main loop
    ImGuiIO& io = ImGui::GetIO();

    // Our state
    int counter = 0;
    bool p_open = true;

    int current_speed_mode = 1; // default 1: medium
    int speed_mode = 1;
        
    // init network
    // check for network errors
    auto init_result  = init::init_network(ip, port);
    if (!init_result) {
        std::println("Failed to init network.\nErr: {}", init_result.error());
        return 1;
    }

    // If all went as expected extract socket
    SOCKET socket = init_result.value();
    // load images for arrows
    ArrowImages arrow_images = arrows::load_arrow_images();

    // Main loop
    while (!window::is_done()) {
        // Handle all window events
        window::handle_events();

        if(net::user_input::should_retransmit_input()) {
            net::user_input::send_input_state(input_handler::get_input_state());
        }

        // If we aren't authenticated, try re-sending the auth request
        static auto last_auth_send= timer::now();
        if (!net::auth::is_authenticated()) {

            // If the last auth send was longer than 1s ago, resend
            if (timer::duration_millis(last_auth_send, timer::now()) > 1000) {
                auto auth_ret = net::auth::send_auth();
                if (!auth_ret)
                    std::println("Failed to send re-send auth request. Err {}", net::error::to_string(auth_ret.error()));

                last_auth_send = timer::now();
            }
        }

        // send heartbeat
        static auto last_heartbeat_send = timer::now();
        if (timer::duration_millis(last_heartbeat_send, timer::now()) > 100){
            last_heartbeat_send = timer::now();
            net::heartbeat::send_heartbeat();
        }
        
        if (!heartbeat_header::is_connection_alive() && // Check the timer so that we don't instantly unauth
            timer::duration_millis(last_auth_send, timer::now()) > 2000) {
            net::auth::set_unauthenticated();
        }

        auto processing_result = net::packet_handling::process_packets(socket);
        if (!processing_result) {
            std::println("Failed to process packet. Err: {}", net::error::to_string(processing_result.error()));

        }

        // If the window is minimized we don't want to render at the normal framerate
        if (SDL_GetWindowFlags(window::SDL::get_window()) & SDL_WINDOW_MINIMIZED) {
            SDL_Delay(10);
            continue;
        }

        input_handler::InputState input_state = input_handler::get_input_state();

        // checking speed mode 
        if (speed_mode != current_speed_mode) {
            net::user_input::send_speed_mode_state(speed_mode);
            current_speed_mode = speed_mode;
        }
        
        // Here the actual frame starts
        window::rendering::begin_frame();

        if (p_open) {
            ImGuiViewport* viewport = ImGui::GetMainViewport();
            ImGui::SetNextWindowPos(viewport->WorkPos);
            ImGui::SetNextWindowSize(viewport->WorkSize);

            ImGuiWindowFlags window_flags = 0;
            window_flags |= ImGuiWindowFlags_NoCollapse;
            window_flags |= ImGuiWindowFlags_NoResize;

            ImGui::Begin("CAR-E PC", &p_open, window_flags);

            ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);

            ui::draw_network_connection();

            ImGui::Text("Avg input latency: %d ms", net::latency::get_avg_input_latency());

            ImGui::Text(std::format("Current Speed Mode Value: {}", speed_mode).c_str());

            UltrasonicSensorData sensor_data = data_bridge::retreive::ultrasonic_data();

            ui::draw_radar(sensor_data);

            ImGui::Text("X-gForce: %.2f g, Y-gForce: %.2f g, Z-gForce: %.2f g", accel_stability::return_axis_gforce('x'), accel_stability::return_axis_gforce('y'), accel_stability::return_axis_gforce('z'));

            ImGui::Text("Stability status: %s", accel_stability::stability_check());

            ImGui::Text("Left: %d cm, Right: %d cm, Straight %d cm", sensor_data.left, sensor_data.right, sensor_data.straight);
            
            if (sensor_data.left < 10 || sensor_data.right < 10 || sensor_data.straight < 10) {
                if (net::auth::is_authenticated() && (sensor_data.left != 0 || sensor_data.right != 0 || sensor_data.straight != 0)) {
                    ui::draw_danger_notification();
                }
            }

            WifiData wifi_data = data_bridge::retreive::dbm_data();
            ui::draw_connection_status(wifi_data.dbm);

            ui::draw_arrows(input_state, arrow_images);

            ui::draw_speed_mode_buttons(&speed_mode);
            
            ImGui::End();
        }

        if (!p_open) {
            window::set_done(true);
        }

        // Renders the frame
        window::rendering::end_frame();
    }

    // Cleanup all the graphical resources before exit
    window::cleanup();

    // Cleanup all the network resources before exit
    net::cleanup();

    return 0;
}
