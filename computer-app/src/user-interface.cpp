#include "imgui.h"
#include "input-handler.h"
#include "window.h"
#include "image-loader.h"
#include "networking.h"
#include "color.h"
#include "data-bridge.h"

#include <print>

namespace ui {
    // draws image on the imgui screen
    void draw_arrows(input_handler::InputState input_state, ArrowImages arrow_images) {

        ImGui::NewLine();
        ImGui::SetCursorPosX(200.0f / 2.0f);

        if (input_state.forward == 1) {
            ImGui::Image((ImTextureID)arrow_images.arrow_up.texture, ImVec2((float)arrow_images.arrow_up.image_width / 2.0f, (float)arrow_images.arrow_up.image_height / 2.0f));
        } else {
            ImGui::Image((ImTextureID)arrow_images.arrow_up_pressed.texture, ImVec2((float)arrow_images.arrow_up_pressed.image_width / 2.0f, (float)arrow_images.arrow_up_pressed.image_height / 2.0f));
        }

        if (input_state.left == 1) {
            ImGui::Image((ImTextureID)arrow_images.arrow_left.texture, ImVec2((float)arrow_images.arrow_left.image_width / 2.0f, (float)arrow_images.arrow_left.image_height / 2.0f));
        } else {
            ImGui::Image((ImTextureID)arrow_images.arrow_left_pressed.texture, ImVec2((float)arrow_images.arrow_left_pressed.image_width / 2.0f, (float)arrow_images.arrow_left_pressed.image_height / 2.0f));
        }

        ImGui::SameLine();

        if (input_state.backward == 1) {
            ImGui::Image((ImTextureID)arrow_images.arrow_down.texture, ImVec2((float)arrow_images.arrow_down.image_width / 2.0f, (float)arrow_images.arrow_down.image_height / 2.0f));
        } else {
            ImGui::Image((ImTextureID)arrow_images.arrow_down_pressed.texture, ImVec2((float)arrow_images.arrow_down_pressed.image_width / 2.0f, (float)arrow_images.arrow_down_pressed.image_height / 2.0f));
        }

        ImGui::SameLine();

        if (input_state.right == 1) {
            ImGui::Image((ImTextureID)arrow_images.arrow_right.texture, ImVec2((float)arrow_images.arrow_right.image_width / 2.0f, (float)arrow_images.arrow_right.image_height / 2.0f));
        } else {
            ImGui::Image((ImTextureID)arrow_images.arrow_right_pressed.texture, ImVec2((float)arrow_images.arrow_right_pressed.image_width / 2.0f, (float)arrow_images.arrow_right_pressed.image_height / 2.0f));
        }
    }

    // displays network status
    void draw_network_connection() {
        ImGui::Text("Network status: ");

        ImGui::SameLine();
        if (net::auth::is_authenticated()) {
            ImGui::PushStyleColor(ImGuiCol_Text, color::green);
            ImGui::Text("Connected");
            ImGui::PopStyleColor();
        } else {
            ImGui::PushStyleColor(ImGuiCol_Text, color::red);
            ImGui::Text("Unconnected");
            ImGui::PopStyleColor();
        }
    }

    // displays speed mode buttons
    void draw_speed_mode_buttons(int* speed_mode) {
        ImGui::Text("Speed Mode:");
        ImGui::RadioButton("Slow", speed_mode, 0);
        ImGui::SameLine();
        ImGui::RadioButton("Medium", speed_mode, 1);
        ImGui::SameLine();
        ImGui::RadioButton("Fast", speed_mode, 2);
        ImGui::Text(std::format("Current Speed Mode Value: {}", *speed_mode).c_str());
    }

    void draw_connection_status(long dbm) {
        ImGui::Text("Network Strength: ");

        //dbm being less than 0 is a given if data is received. Otherwise, one can assume that it isn't being received.
        if (dbm < 0) {

            if (dbm <= -20 && dbm > -70) {
                ImGui::PushStyleColor(ImGuiCol_Text, color::green);
                ImGui::SameLine();
                ImGui::Text("Good Connection!");
                ImGui::PopStyleColor();
            }

            else if (dbm <= -70 && dbm > -85) {
                ImGui::PushStyleColor(ImGuiCol_Text, color::yellow);
                ImGui::SameLine();
                ImGui::Text("OK Connection!");
                ImGui::PopStyleColor();
            }

            else if (dbm <= -85) {
                ImGui::PushStyleColor(ImGuiCol_Text, color::red);
                ImGui::SameLine();
                ImGui::Text("Bad Connection!");
                ImGui::PopStyleColor();        
            }
        }
        else {
            ImGui::PushStyleColor(ImGuiCol_Text, color::grey);
            ImGui::SameLine();
            ImGui::Text("No Connection Data Received!");
            ImGui::PopStyleColor();
        
        }

        ImGui::SameLine();
        ImGui::Text(" {%d}", dbm);
    }
}