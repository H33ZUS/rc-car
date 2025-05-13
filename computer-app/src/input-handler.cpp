#include "input-handler.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_keycode.h"

#include <vector>
#include <string>
namespace input_handler {
    namespace internal {
        InputState current_state = { };
        input_callback_t *on_update_callback;
    }

    std::vector<std::string> log_entries;
    const size_t max_size = 10;

    void add_entry(const std::string& key_name) {
        log_entries.push_back(std::string("Pressed: ") + key_name); // Add new entry to the end

        // Keep the log size limited
        while (log_entries.size() > max_size) {
            log_entries.erase(log_entries.begin()); // Remove the oldest entry from the beginning
        }
    }

    void process_keypress(const SDL_Event &event, log_key_event_t log_callback) {
        if (event.type != SDL_EVENT_KEY_DOWN && event.type != SDL_EVENT_KEY_UP) {
            return;
        }

        bool is_press_down = event.type == SDL_EVENT_KEY_DOWN;
        // If any key presses are registered, calls callback at the end
        bool has_updated = true;

        switch (event.key.key) {
            case SDLK_UP:
                internal::current_state.forward = is_press_down;
                if (is_press_down && log_callback) log_callback("UP");
                break;
            case SDLK_DOWN:
                internal::current_state.backward= is_press_down;
                if (is_press_down && log_callback) log_callback("DOWN");
                break;
            case SDLK_LEFT:
                internal::current_state.left = is_press_down;
                if (is_press_down && log_callback) log_callback("LEFT");
                break;
            case SDLK_RIGHT:
                internal::current_state.right = is_press_down;
                if (is_press_down && log_callback) log_callback("RIGHT");
                break;
            default:
                has_updated = false;
                break;
        }

        if (has_updated && internal::on_update_callback)
            internal::on_update_callback(internal::current_state);
    }

    const InputState& get_input_state() {
        return internal::current_state;
    }

    std::expected<void, Error> register_key_event_callback(input_callback_t* callback_fn) {
        if (internal::on_update_callback != nullptr)
            return std::unexpected(Error::CallbackAlreadyRegistered);

        internal::on_update_callback = callback_fn;
        return { };
    }
}
