#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <stdint.h>
#include <expected>
#include <string>
#include <vector>

#include "SDL3/SDL_events.h"

namespace input_handler {

    enum class Error {
        CallbackAlreadyRegistered,
    };

    struct InputState {
        uint8_t forward;
        uint8_t backward;
        uint8_t left;
        uint8_t right;
    };

    typedef void input_callback_t(const InputState&);

    // vector to save key presses
    extern std::vector<std::string> log_entries;

    using log_key_event_t = void(*)(const std::string& key_name);

    // Intercepts keypresses in the SDL event handler
    void process_keypress(const SDL_Event& event, log_key_event_t log_callback = nullptr);

    // Adds key presses to log_entries
    void add_entry(const std::string& key_name);

    // Retrieves a read-only view of the current input state
    const InputState& get_input_state();

    std::expected<void, Error> register_key_event_callback(input_callback_t* callback_fn);
}

#endif // INPUT_HANDLER_H
