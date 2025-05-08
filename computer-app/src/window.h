#include <SDL3/SDL.h>
#include "input-handler.h"

namespace window {
    namespace SDL {
        // Returns the internal SDL window in case it's needed
        SDL_Window* get_window();

        SDL_Renderer* get_renderer();

        struct Image {
            SDL_Texture* texture;
            int image_width;
            int image_height;
        };

        Image load_texture(const char* file_path);
    }

    namespace rendering {
        // Called at the start of each frame 
        void begin_frame();

        // Called at the end of each frame
        void end_frame();
    }

    // Sets up a window from scratch, initializes SDL and Imgui
    bool init();

    // Handles all events tied to the window, keypresses, resizing etc. and passes it to imgui
    // MUST be called in the main loop, otherwise no input will be passed to imgui
    void handle_events(input_handler::log_key_event_t log_callback);

    // Returns a bool that indicates if the main loop should continue or not
    const bool& is_done();

    void set_done(bool state);

    // Called right before the program exits to cleanup all the resources
    void cleanup();

}

