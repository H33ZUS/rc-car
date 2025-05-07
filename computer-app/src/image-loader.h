#ifndef IMAGE_LOADER_H
#define IMAGE_LOADER_H

#include "SDL3/SDL.h"

bool load_texture_from_memory(const void* data, size_t data_size, SDL_Renderer* renderer, SDL_Texture** out_texture, int* out_width, int* out_height);

bool load_texture_from_file(const char* file_name, SDL_Renderer* renderer, SDL_Texture** out_texture, int* out_width, int* out_height);

#endif // IMAGE_LOADER_H