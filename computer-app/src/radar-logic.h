#ifndef RADAR_LOGIC
#define RADAR_LOGIC

#include "imgui.h"
#include "network/custom-protocol.h"

namespace radar {

    struct ObstacleLine {
        ImVec2 start;
        ImVec2 end;
    };

    namespace internal {
        const float fov = 15;
        const int max_length = 500;
        float get_line_height(float distance);
        float distance_convert(float distance);
    }

    void set_values(UltrasonicSensorData data, ImVec2 position, int height, int width);
    ImVec2 center();
    float radius();
    float inner_radius(int iteration);
    ObstacleLine obstacle(int direction);
}

#endif // RADAR_LOGIC