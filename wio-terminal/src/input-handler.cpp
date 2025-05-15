#include "input-handler.h"
#include "custom-protocol.h"

namespace input_handler {
  namespace internal {
    InputState current_state = { }; 
  }

  void process_input_data(const InputData &input_data) {
    internal::current_state.forward  = input_data.f;
    internal::current_state.backward = input_data.b;
    internal::current_state.left     = input_data.l;
    internal::current_state.right    = input_data.r;
  }

  const InputState& get_state() {
    return internal::current_state;
  }

  void clear_input() {
    internal::current_state.forward  = false;
    internal::current_state.backward = false;
    internal::current_state.left     = false;
    internal::current_state.right    = false;
  }
}
