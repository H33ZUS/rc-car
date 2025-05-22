#include "window.h"
#include "timer.h"
#include "user-interface.h"
#include "data-bridge.h"
#include "radar-logic.h"
#include "network-initialization.h"

#include "color.h"
#include "imgui.h"
#include <cstdint>
#include <cstdlib>
#include <print>
#include <cmath>
#include <math.h>

#include "heartbeat.h"

bool suspect_tilt;

const char* suspect_tilt_status;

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
        if (!net::auth::is_authenticated()) {
            static auto last_send = timer::now();

            // If the last auth send was longer than 1s ago, resend
            if (timer::duration_millis(last_send, timer::now()) > 1000) {
                auto auth_ret = net::auth::send_auth();
                if (!auth_ret)
                    std::println("Failed to send re-send auth request. Err {}", net::error::to_string(auth_ret.error()));

                last_send = timer::now();
            }
        }

        // send heartbeat
        static auto last_heartbeat_send = timer::now();
        if (timer::duration_millis(last_heartbeat_send, timer::now()) > 300){
            last_heartbeat_send = timer::now();
            net::heartbeat::send_heartbeat();
        }
        
        if (!heartbeat_header::is_connection_alive()) {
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

            ImVec2 position = ImGui::GetCursorScreenPos();

            AccelerometerData accel_data = data_bridge::retreive::accelerometer_data();
            float x_gforce_rounded = roundf(accel_data.x_gforce * 100) / 100;
            float y_gforce_rounded = roundf(accel_data.y_gforce * 100) / 100;
            float z_gforce_rounded = roundf(accel_data.z_gforce * 100) / 100;

            ImGui::Text("X-gForce: %.2f g, Y-gForce: %.2f g, Z-gForce: %.2f g", x_gforce_rounded, y_gforce_rounded, z_gforce_rounded);
        
            static auto stability_check = timer::now();
            if (y_gforce_rounded < -0.15 || y_gforce_rounded > 0.15) {
                if (timer::duration_millis(stability_check, timer::now()) > 1000) {
                    suspect_tilt = true;
                }
            }
            else {
                suspect_tilt = false;
            }

            if (suspect_tilt == true) {
                suspect_tilt_status = "Bad Stability";
            }
            else {
                suspect_tilt_status = "Ok Stability";
            }

            ImGui::Text("Stability status: %s", suspect_tilt_status);
            
            UltrasonicSensorData sensor_data = data_bridge::retreive::ultrasonic_data();
            
            ImVec2 window_size = ImGui::GetWindowSize();
            radar::set_values(sensor_data, position, window_size.y, window_size.x);

            ImVec2 center = radar::center();

            //draws background circle and inner dot
            float radius = radar::radius();
            ImGui::GetWindowDrawList()->AddCircleFilled(center, radius, color::IM::radar_green);
            ImGui::GetWindowDrawList()->AddCircleFilled(center, 2, color::IM::radar_outline);

            //draws rings
            for (int i = 0; i < 6; i++) {
                float inner_radius = radar::inner_radius(i);
                ImGui::GetWindowDrawList()->AddCircle(center, inner_radius , color::IM::radar_outline,50,  3.0f);
            }

            // draw obstacle position
            for (int i = 0; i < 3; i++ ) {
                radar::ObstacleLine obstacle = radar::obstacle(i);
                ImGui::GetWindowDrawList()->AddLine(obstacle.start, obstacle.end, color::IM::red, 5.0f);
            } 

            ImGui::Text("Left: %d cm, Right: %d cm, Straight %d cm", sensor_data.left, sensor_data.right, sensor_data.straight);
            if (sensor_data.left < 10 || sensor_data.right < 10 || sensor_data.straight < 10) {

                if (net::auth::is_authenticated() && (sensor_data.left != 0 || sensor_data.right != 0 || sensor_data.straight != 0)) {
                    ImGui::OpenPopup("Object detected");
            
                    if (ImGui::BeginPopupModal("Object detected", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
                        ImGui::Text("Danger, you are close to something!");
                        ImGui::EndPopup();
                    }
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