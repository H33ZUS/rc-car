#define _CRT_SECURE_NO_WARNINGS
#define STB_IMAGE_IMPLEMENTATION

#include "stb_image.h"
#include "SDL3/SDL.h"
#include "imgui.h"
#include "window.h"
#include "image-loader.h"

bool load_texture_from_memory(const void* data, size_t data_size, SDL_Renderer* renderer, SDL_Texture** out_texture, int* out_width, int* out_height) {
    int image_width = 0;
    int image_height = 0;
    int channels = 4;
    unsigned char* image_data = stbi_load_from_memory((const unsigned char*)data, (int)data_size, &image_width, &image_height, NULL, 4);

    // Error handling for image loading
    if (image_data == nullptr) {
        fprintf(stderr, "Failed to load image: %s\n", stbi_failure_reason());
        return false;
    }

    // Creating SDL surface
    int pitch = channels * image_width;
    SDL_Surface* surface = SDL_CreateSurfaceFrom(image_width, image_height, SDL_PIXELFORMAT_RGBA32, (void*)image_data, pitch);

    // Error handling for creating SDL surface
    if (surface == nullptr) {
        fprintf(stderr, "Failed to create SDL surface: %s\n", SDL_GetError());
        return false;
    }

    // Creating SDL texture
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

    // Error handling for creating SDL texture
    if (texture == nullptr) {
        fprintf(stderr, "Failed to create SDL texture: %s\n", SDL_GetError());
    }

    *out_texture = texture;
    *out_width = image_width;
    *out_height = image_height;

    SDL_DestroySurface(surface);
    stbi_image_free(image_data);

    return true;
}

bool load_texture_from_file(const char* file_name, SDL_Renderer* renderer, SDL_Texture** out_texture, int* out_width, int* out_height) {
    FILE* f = fopen(file_name, "rb");
    if (f == NULL) {
        return false;
    }

    fseek(f, 0, SEEK_END);
    size_t file_size = (size_t)ftell(f);
    if (file_size == -1) {
        return false;
    }

    fseek(f, 0, SEEK_SET);
    void* file_data = IM_ALLOC(file_size);
    fread(file_data, 1, file_size, f);
    fclose(f);
    bool ret = load_texture_from_memory(file_data, file_size, renderer, out_texture, out_width, out_height);
    IM_FREE(file_data);
    return ret;
}

namespace arrows {

    ArrowImages load_arrow_images() {

        window::SDL::Image arrow_right = window::SDL::load_texture("../../images/arrow_right.png");
        window::SDL::Image arrow_right_pressed = window::SDL::load_texture("../../images/arrow_right_blue.png");
        window::SDL::Image arrow_left = window::SDL::load_texture("../../images/arrow_left.png");
        window::SDL::Image arrow_left_pressed = window::SDL::load_texture("../../images/arrow_left_blue.png");
        window::SDL::Image arrow_up = window::SDL::load_texture("../../images/arrow.png");
        window::SDL::Image arrow_up_pressed = window::SDL::load_texture("../../images/arrow_straight_blue.png");
        window::SDL::Image arrow_down = window::SDL::load_texture("../../images/arrow_down.png");
        window::SDL::Image arrow_down_pressed = window::SDL::load_texture("../../images/arrow_down_blue.png");

        ArrowImages arrow_images;

        arrow_images.arrow_right = arrow_right;
        arrow_images.arrow_right_pressed = arrow_right_pressed;
        arrow_images.arrow_left = arrow_left;
        arrow_images.arrow_left_pressed = arrow_left_pressed;
        arrow_images.arrow_up = arrow_up;
        arrow_images.arrow_up_pressed = arrow_up_pressed;
        arrow_images.arrow_down = arrow_down;
        arrow_images.arrow_down_pressed = arrow_down_pressed;

        return arrow_images;
    }
}