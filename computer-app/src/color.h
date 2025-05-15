#ifndef COLOR_H
#define COLOR_H
#include "imgui.h"

namespace color{
    inline ImVec4 red = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
    inline ImVec4 green = ImVec4(0.0f, 1.0f, 0.0f, 1.0f);
    inline ImVec4 grey = ImVec4(0.25f, 0.25f, 0.30f, 1.0f);
    inline ImVec4 yellow = ImVec4(1.0f, 1.0f, 0.0f, 1.0f);

    namespace IM{
    inline ImU32 radar_green = IM_COL32(11, 106, 8, 255);
    inline ImU32 radar_outline = IM_COL32(6, 53, 4, 255);
    inline ImU32 red = IM_COL32(255, 0, 0, 255);
    }
}

#endif //COLOR_H
