#include "input-handler.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_keycode.h"

namespace input_handler {
    namespace internal {
        InputState current_state = { };
        input_callback_t *on_update_callback;
    }

    void process_keypress(const SDL_Event &event) {
        if (event.type != SDL_EVENT_KEY_DOWN && event.type != SDL_EVENT_KEY_UP) {
            return;
        }

        bool is_press_down = event.type == SDL_EVENT_KEY_DOWN;
        // If any key presses are registered, calls callback at the end
        bool has_updated = true;

        switch (event.key.key) {
            case SDLK_UP:
                internal::current_state.forward = is_press_down;
                break;
            case SDLK_DOWN:
                internal::current_state.backward= is_press_down;
                break;
            case SDLK_LEFT:
                internal::current_state.left = is_press_down;
                break;
            case SDLK_RIGHT:
                internal::current_state.right = is_press_down;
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
