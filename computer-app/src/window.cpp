#include "window.h"
#include "input-handler.h"
#include "color.h"
#include "image-loader.h"

#include "SDL3/SDL_events.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

#include <print>

namespace window {
    namespace internal {
        bool done = false;
        SDL_Window* window = nullptr;
        SDL_Renderer* renderer = nullptr;
    }

    namespace SDL {
        SDL_Window* create_window(const char* title, Uint32 window_flags, int width, int height) {
            // Create window with SDL_Renderer graphics context
            SDL_Window* window = SDL_CreateWindow(title, width, height, window_flags);
            if (window == nullptr) {
                std::println("Error: SDL_CreateWindow(): {}", SDL_GetError());
                return nullptr;
            }

            return window;
        }

        SDL_Renderer* create_renderer(SDL_Window* window) {
            SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
            SDL_SetRenderVSync(renderer, 1);
            if (renderer == nullptr) {
                SDL_Log("Error: SDL_CreateRenderer(): %s\n", SDL_GetError());
                return nullptr;
            }

            return renderer;
        }

        // Initializes SDL must be called before any other SDL calls
        bool init() {
            if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
                std::println("Error: SDL_Init(): {}", SDL_GetError());
                return false;
            }
            return true;
        }

        SDL_Window* get_window() {
            return internal::window;
        } 

        SDL_Renderer* get_renderer() {
            return internal::renderer;
        }

        Image load_texture(const char* file_path) {
            Image image = {};

            bool ret = load_texture_from_file(file_path, internal::renderer, &image.texture, &image.image_width, &image.image_height);

            return image;
        }
    }

    namespace rendering {
        void begin_frame() {
            // Start the Dear ImGui frame
            ImGui_ImplSDLRenderer3_NewFrame();
            ImGui_ImplSDL3_NewFrame();
            ImGui::NewFrame();
        }

        void end_frame() {
            ImGui::Render();
            SDL_SetRenderDrawColorFloat(internal::renderer, color::grey.x, color::grey.y, color::grey.z, color::grey.w);
            SDL_RenderClear(internal::renderer);
            ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), internal::renderer);
            SDL_RenderPresent(internal::renderer);
        }
    }

    namespace imgui {
        ImFont* FontBase = nullptr;

        // Sets up the imgui context and io configflags
        void setup_context() {
            IMGUI_CHECKVERSION();
            ImGui::CreateContext();
            ImGuiIO& io = ImGui::GetIO();
            io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
            // io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

            io.Fonts->Clear(); // Clear any default fonts loaded

            const char* font_path = "fonts/tahoma.ttf";
            FILE* font_file = fopen(font_path, "rb");
            if (font_file) {
                fclose(font_file);
                FontBase = io.Fonts->AddFontFromFileTTF(font_path, 28.0f);
            } else {
                fprintf(stderr, "Error: Font file not found: %s\n", font_path);
                FontBase = io.Fonts->AddFontDefault();
            }

            FontBase = io.Fonts->AddFontFromFileTTF(font_path, 28.0f);

            io.FontDefault = FontBase;
        }

        // Initalizes the rendering backend for imgui in our case SDL3
        void init_renderer() {
            ImGui_ImplSDL3_InitForSDLRenderer(window::internal::window, window::internal::renderer);
            ImGui_ImplSDLRenderer3_Init(window::internal::renderer);
        }

        // Applies colorscheme to imgui
        void set_style() {
            ImGui::StyleColorsDark();
        }
    }

    bool init() {
        if (!SDL::init()) {
            return false;
        }

        const Uint32 window_flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN | SDL_WINDOW_BORDERLESS;

        SDL_DisplayID display_id = SDL_GetPrimaryDisplay();
        if (display_id == 0) {
            fprintf(stderr, "Error: Could not get primary display: %s\n", SDL_GetError());
            return false; // Cannot proceed without display info
        }

        const SDL_DisplayMode *display_mode_ptr = SDL_GetCurrentDisplayMode(display_id);
        if (display_mode_ptr == NULL) {
            fprintf(stderr, "Error: Could not get current display mode: %s\n", SDL_GetError());
            return false; // Cannot proceed without display mode info
        }

        int screen_width = display_mode_ptr->w;
        int screen_height = display_mode_ptr->h;

        SDL::init();

        internal::window = window::SDL::create_window("A-Car controller", window_flags, screen_width, screen_height);
        if (!internal::window) {
            return false;
        }

        internal::renderer = window::SDL::create_renderer(internal::window);
        if (!internal::renderer) {
            return false;
        }

        SDL_SetWindowPosition(internal::window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
        SDL_ShowWindow(internal::window);

        window::imgui::setup_context();
        window::imgui::set_style();
        window::imgui::init_renderer();

        return true;
    }

    void handle_events(input_handler::log_key_event_t log_callback) {
        SDL_Event event;
        static int counter = 0;
        while (SDL_PollEvent(&event)) {
          static int last_send = 0;

            if (event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP) {
                // Call input_handler::process_keypress with the event AND the log callback
                input_handler::process_keypress(event, log_callback);
            } else {
                ImGui_ImplSDL3_ProcessEvent(&event);
            }

            if (event.type == SDL_EVENT_QUIT)
                internal::done = true;
            if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID == SDL_GetWindowID(internal::window))
                internal::done = true;
        }
    }

    void cleanup() {
        ImGui_ImplSDLRenderer3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();

        SDL_DestroyRenderer(internal::renderer);
        SDL_DestroyWindow(internal::window);
        SDL_Quit();

        // Finally, clear these just to be extra careful
        internal::renderer = nullptr;
        internal::window = nullptr;
    }

    void set_done(bool state) {
        internal::done = state;
    }

    const bool& is_done() {
      return internal::done;
    }
}
