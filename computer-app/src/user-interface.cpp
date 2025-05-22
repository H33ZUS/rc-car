#include "user-interface.h"
#include "imgui.h"
#include "input-handler.h"
#include "network/custom-protocol.h"
#include "window.h"
#include "image-loader.h"
#include "networking.h"
#include "color.h"
#include "data-bridge.h"
#include "radar-logic.h"

#include <print>
#include <cmath>

namespace ui {
    // draws image on the imgui screen
    void draw_arrows(input_handler::InputState input_state, ArrowImages arrow_images) {

        // Get the max content region of the ImGui screen ((x, y) coordinates of the bottom right corner)
        ImVec2 content_region_max = ImGui::GetContentRegionMax();

        float scale_factor = window::imgui::get_height_scale_factor();

        // Get the width and height for up and down arrows
        float up_down_arrow_width = ((float) arrow_images.arrow_up.image_width / 1.5f) * scale_factor;
        float up_down_arrow_height = ((float) arrow_images.arrow_up.image_height / 1.5f) * scale_factor;

        // Get the width and height for left and right arrows
        float left_right_arrow_width = ((float)arrow_images.arrow_left.image_width / 1.5f) * scale_factor;
        float left_right_arrow_height = ((float)arrow_images.arrow_left.image_height / 1.5f) * scale_factor;

        // Get the spacing between the arrows
        float spacing_x = ImGui::GetStyle().ItemSpacing.x * scale_factor;
        float spacing_y = ImGui::GetStyle().ItemSpacing.y * scale_factor;

        // Get the total width of the bottom row (3 arrows + 2 spacings)
        float bottom_row_width = (left_right_arrow_width * 2) + up_down_arrow_width + (spacing_x * 2);

        // Padding is needed so the arrows are not directly aligned to the edges of the screen
        float padding_right = 20.0f * scale_factor;
        float padding_bottom = 20.0f * scale_factor;

        // Get the y position of the top and bottom row
        float bottom_row_y = content_region_max.y - up_down_arrow_height - padding_bottom;
        float top_row_y = bottom_row_y - up_down_arrow_height - spacing_y;

        // Get the starting x position of the bottom row
        float bottom_row_start_x = content_region_max.x - bottom_row_width - padding_right;

        // Get the starting x position of the top row
        float up_arrow_start_x = bottom_row_start_x + left_right_arrow_width + (spacing_x / scale_factor);

        up_arrow_start_x = std::floorf(up_arrow_start_x);
        top_row_y = std::floorf(top_row_y);
        bottom_row_start_x = std::floorf(bottom_row_start_x);
        bottom_row_y = std::floorf(bottom_row_y);

        // Draw the up arrow
        ImGui::SetCursorPos(ImVec2(up_arrow_start_x, top_row_y));
        if (input_state.forward == 1) {
            ImGui::Image((ImTextureID)arrow_images.arrow_up.texture, ImVec2(up_down_arrow_width, up_down_arrow_height));
        } else {
            ImGui::Image((ImTextureID)arrow_images.arrow_up_pressed.texture, ImVec2(up_down_arrow_width, up_down_arrow_height));
        }

        // Draw the left, down and right arrows
        ImGui::SetCursorPos(ImVec2(bottom_row_start_x, bottom_row_y));

        if (input_state.left == 1) {
            ImGui::Image((ImTextureID)arrow_images.arrow_left.texture, ImVec2(left_right_arrow_width, left_right_arrow_height));
        } else {
            ImGui::Image((ImTextureID)arrow_images.arrow_left_pressed.texture, ImVec2(left_right_arrow_width, left_right_arrow_height));
        }

        ImGui::SameLine();

        if (input_state.backward == 1) {
            ImGui::Image((ImTextureID)arrow_images.arrow_down.texture, ImVec2(up_down_arrow_width, up_down_arrow_height));
        } else {
            ImGui::Image((ImTextureID)arrow_images.arrow_down_pressed.texture, ImVec2(up_down_arrow_width, up_down_arrow_height));
        }

        ImGui::SameLine();

        if (input_state.right == 1) {
            ImGui::Image((ImTextureID)arrow_images.arrow_right.texture, ImVec2(left_right_arrow_width, left_right_arrow_height));
        } else {
            ImGui::Image((ImTextureID)arrow_images.arrow_right_pressed.texture, ImVec2(left_right_arrow_width, left_right_arrow_height));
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

        float scale_factor = window::imgui::get_height_scale_factor();

        float left_padding = 20.0f * scale_factor;
        float bottom_padding = 20.0f * scale_factor;

        // Make style elements for buttons bigger
        ImGuiStyle& style = ImGui::GetStyle();
        float original_frame_padding_x = style.FramePadding.x;
        float original_frame_padding_y = style.FramePadding.y;
        float original_item_spacing_x = style.ItemSpacing.x;

        style.FramePadding.x = 20.0f * scale_factor;
        style.FramePadding.y = 10.0f * scale_factor;
        style.ItemSpacing.x = 30.0f * scale_factor;

        // Make the font larger
        ImGui::PushFont(window::imgui::get_font_large());

        // Calculate height coordinate
        float speed_mode_label_height = ImGui::GetTextLineHeightWithSpacing();
        float radio_button_row_height = ImGui::GetFrameHeight(); 

        float total_block_height = (speed_mode_label_height * 2) + style.ItemSpacing.y + radio_button_row_height + style.ItemSpacing.y;

        ImVec2 content_region_max = ImGui::GetWindowContentRegionMax(); // Bottom-right corner of the window's content area
        float target_y = content_region_max.y - total_block_height - bottom_padding;

        // Draw speed mode buttons
        ImGui::SetCursorPos(ImVec2(left_padding, target_y));
        
        ImGui::Text("Speed Mode:");
        ImGui::NewLine();
        ImGui::RadioButton(" Slow", speed_mode, 0);
        ImGui::SameLine();
        ImGui::RadioButton(" Medium", speed_mode, 1);
        ImGui::SameLine();
        ImGui::RadioButton(" Fast", speed_mode, 2);

        // Reset font to default size
        ImGui::PopFont();

        // Reset style changes to default
        style.FramePadding.x = original_frame_padding_x;
        style.FramePadding.y = original_frame_padding_y;
        style.ItemSpacing.x = original_item_spacing_x;
    }

    void draw_connection_status(long dbm) {
        ImGui::Text("Network Strength: ");

        //dbm being less than 0 is a given if data is received. Otherwise, one can assume that it isn't being received.
        if (dbm < 0) {

            if (dbm <= -20 && dbm > -55) {
                ImGui::PushStyleColor(ImGuiCol_Text, color::green);
                ImGui::SameLine();
                ImGui::Text("Good Connection!");
                ImGui::PopStyleColor();
            }

            else if (dbm <= -55 && dbm > -75) {
                ImGui::PushStyleColor(ImGuiCol_Text, color::yellow);
                ImGui::SameLine();
                ImGui::Text("OK Connection!");
                ImGui::PopStyleColor();
            }

            else if (dbm <= -75) {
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

    void draw_radar(UltrasonicSensorData sensor_data) {

        ImVec2 position = ImGui::GetCursorScreenPos();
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
    }

    void draw_danger_notification() {
        ImGui::OpenPopup("Object detected");
        if (ImGui::BeginPopupModal("Object detected", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::Text("Danger, you are close to something!");
            ImGui::EndPopup();
        }
    }
}