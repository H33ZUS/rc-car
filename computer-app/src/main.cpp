#include "network/custom-protocol.h"
#include "window.h"
#include "networking.h"
#include "input-handler.h"
#include "timer.h"
#include "user-interface.h"
#include "image-loader.h"
#include "data-bridge.h"

#include "color.h"
#include "imgui.h"
#include <cstdlib>
#include <print>


namespace connection {
    constexpr int TIMEOUT_MS 2000;
    bool lost = false;
    bool popup_shown = false;

    bool check_timeout(){
        auto now = timer::now();
        auto time_since_response = timer::duration_millis(net::internal::last_heartbeat_response, now);


        if (time_since_response > TIMEOUT_MS && !lost){
            lost = true;
            popup_shown = false;
            std::println("Connection to Wio terminal lost");
            return true;
        } else if (time_since_response <= TIMEOUT_MS && lost){
            lost = false;
            std::println("Connection to Wio terminal restored")
        }
        return false;
    }

}

// Main code
int main(int argc, char** argv) {

    if (argc != 3) {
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
    int speed_mode = 1;

    // init network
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

    ArrowImages arrow_images = arrows::load_arrow_images();

    }

    // Main loop
    while (!window::is_done()) {
        // Handle all window events
        window::handle_events(&input_handler::add_entry);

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

        auto processing_result = net::packet_handling::process_packets(socket.value());
        if (processing_result) {
            last_response_time = timer::now(); // successfully recieved something
        }else {
            std::println("Failed to process packet. Err: {}", net::error::to_string(ret.error()));

        }

        connection::check_timeout();

        // send heartbeat
        static auto last_heartbeat_send = timer::now();
        if (timer::duration_millis(last_heartbeat_send, timer::now()) > 1000){
            last_heartbeat_send = timer::now();

            PacketHeader heartbeat;
            heartbeat.type = DataType::Heartbeat;

            auto send_result = net::transport::send_data(socket_value(), (SOCKET_BUFFER*)&heartbeat, sizeof(heartbeat));

        }

        // If the window is minimized we don't want to render at the normal framerate
        if (SDL_GetWindowFlags(window::SDL::get_window()) & SDL_WINDOW_MINIMIZED) {
            SDL_Delay(10);
            continue;
        }

        input_handler::InputState input_state = input_handler::get_input_state();
        
        // Here the actual frame starts
        window::rendering::begin_frame();

        if (p_open) 
        {
            ImGui::SetNextWindowSize(ImVec2(1920, 1080), ImGuiCond_FirstUseEver);

            ImGui::Begin("CAR-E PC", &p_open, ImGuiWindowFlags_NoCollapse);
            if (ImGui::Button("Button"))
                counter++;

            ImGui::SameLine();
            ImGui::Text("counter = %d", counter);

            ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);

            ImGui::Text("Network status: ");

            ImGui::SameLine();
            if (net::auth::is_authenticated()) {
                ImGui::PushStyleColor(ImGuiCol_Text, color::green);
                ImGui::Text("Connected");
                ImGui::PopStyleColor();
            }
            else {
                ImGui::PushStyleColor(ImGuiCol_Text, color::red);
                ImGui::Text("Unconnected");
                ImGui::PopStyleColor();
            }

            if (connection::lost && !connection::popup_shown){
                ImGui::OpenPopup("Connection Lost");
                connection::popup_shown = true;
            }

            if (ImGui::BeginPopupModal("Connection Lost", nullptr, ImGuiWindowFlags_AlwaysAutoResize)){
                ImGui::Text("Lost connection to Wio terminal");
                ImGui::Text("Please check your network connection");

                if (ImGui::Button("Ok", ImVec2(120, 0))){
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }

            ImGui::Separator();
            ImGui::Text("Speed Mode:");
            ImGui::RadioButton("Slow", &speed_mode, 0);
            ImGui::SameLine();
            ImGui::RadioButton("Medium", &speed_mode, 1);
            ImGui::SameLine();
            ImGui::RadioButton("Fast", &speed_mode, 2);
            ImGui::Text(std::format("Current Speed Mode Value: {}", speed_mode).c_str());

            ImGui::Separator();

            arrows::draw_arrows(input_state, arrow_images);

            UltrasonicSensorData sensor_data = data_bridge::retreive::ultrasonic_data();
            ImGui::Text("Left: %d cm, Right: %d cm, Straight %d cm", sensor_data.left, sensor_data.right, sensor_data.straight);
            if (sensor_data.left < 10 || sensor_data.right < 10 || sensor_data.straight < 10) {
                ImGui::OpenPopup("Object detected");
            
                if (ImGui::BeginPopupModal("Object detected", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
                    ImGui::Text("Danger, you are close to something!");
                    ImGui::EndPopup();
                }
            }

            }
            ImGui::End();
        }

        if (!p_open) 
        {
            window::set_done(true);
        }

        // Renders the frame
        window::rendering::end_frame();

    // Cleanup all the graphical resources before exit
    window::cleanup();

    // Cleanup all the network resources before exit
    net::cleanup();

    return 0;
}
