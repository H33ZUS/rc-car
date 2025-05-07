#ifndef IMAGE_LOADER_H
#define IMAGE_LOADER_H

#include "SDL3/SDL.h"

bool load_texture_from_memory(const void* data, size_t data_size, SDL_Renderer* renderer, SDL_Texture** out_texture, int* out_width, int* out_height);

bool load_texture_from_file(const char* file_name, SDL_Renderer* renderer, SDL_Texture** out_texture, int* out_width, int* out_height);

struct ArrowImages {
    window::SDL::Image arrow_right;
    window::SDL::Image arrow_right_pressed;
    window::SDL::Image arrow_left;
    window::SDL::Image arrow_left_pressed;
    window::SDL::Image arrow_up;
    window::SDL::Image arrow_up_pressed;
    window::SDL::Image arrow_down;
    window::SDL::Image arrow_down_pressed;
};

namespace arrows {
    ArrowImages load_arrow_images();
};

#endif // IMAGE_LOADER_H