#include "imgui.h"
#include "network/custom-protocol.h"
#include "radar-logic.h"
#include <cmath>
#include <numbers>

namespace radar {
    UltrasonicSensorData sensor_data;
    int screen_height;
    int screen_width;
    ImVec2 cursor_pos;

    float current_radius;
    ImVec2 pos;

    namespace internal {

        float get_line_height(float distance) {
            float half_angle_rad = (fov/2) * (std::numbers::pi/180);
            float height = distance * std::tan(half_angle_rad);
            return height;
        }

        float distance_convert(float distance) {
            float ratio = current_radius / max_length;
            float transformed_distance = std::sqrt(distance);
            float max_trans_dist = std::sqrt(500);
            return (transformed_distance / max_trans_dist) * radius();
        }
    }

    void set_values(UltrasonicSensorData data, ImVec2 position, int height, int width) {
        sensor_data = data;
        cursor_pos = position;
        pos = position;
        screen_height = height;
        screen_width = width;
    }

    ImVec2 center() {
        float new_height = screen_height - cursor_pos.y;
        float new_width  = screen_width - cursor_pos.x;

        pos = ImVec2((new_width/2) + cursor_pos.x, (new_height/2) + cursor_pos.y);
        return pos;
    }

    float radius() {
        float new_height = screen_height - cursor_pos.y;

        current_radius = new_height / 2 - 100;
        return current_radius;
    }

    float inner_radius(int iteration) {
        float dist = internal::distance_convert((internal::max_length/5) * iteration);
        //(radius()/5) * iteration
        return dist;
    }

    ObstacleLine obstacle(int direction) {
        float distance;
        float converted_distance;
        ImVec2 start_pos;
        ImVec2 end_pos;
        float line_height;
        ObstacleLine obstacle = { };

        switch (direction) {
            case 0:
            distance = sensor_data.left;
            converted_distance = internal::distance_convert(distance);
            line_height = internal::get_line_height(converted_distance);

            start_pos = ImVec2(pos.x - converted_distance, pos.y + line_height);
            obstacle.start = start_pos;

            end_pos = ImVec2(pos.x - converted_distance, pos.y - line_height);
            obstacle.end = end_pos;
            break;

            case 1:
            distance = sensor_data.straight;
            converted_distance = internal::distance_convert(distance);
            line_height = internal::get_line_height(converted_distance);

            start_pos = ImVec2(pos.x - line_height, pos.y - converted_distance);
            obstacle.start = start_pos;

            end_pos = ImVec2(pos.x + line_height, pos.y - converted_distance);
            obstacle.end = end_pos;
            break;

            case 2:
            distance = sensor_data.right;
            converted_distance = internal::distance_convert(distance);
            line_height = internal::get_line_height(converted_distance);

            start_pos = ImVec2(pos.x + converted_distance, pos.y + line_height);
            obstacle.start = start_pos;

            end_pos = ImVec2(pos.x + converted_distance, pos.y - line_height);
            obstacle.end = end_pos;
            break;

            default:
            distance = 0;
        }

        return obstacle;
    }
}