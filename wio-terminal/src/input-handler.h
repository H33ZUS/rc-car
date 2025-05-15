#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H
#include <stdint.h>

#include "custom-protocol.h"

namespace input_handler {
  struct InputState {
    bool forward = false;
    bool backward = false;
    bool left = false;
    bool right = false;
  };

  void process_input_data(const InputData& input_data);
 
  const InputState& get_state();

  void clear_input();
}

#endif
