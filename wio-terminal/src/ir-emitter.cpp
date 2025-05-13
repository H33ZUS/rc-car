#include "Arduino.h"

#include "ir-interface.h"

namespace ir_emitter {
    namespace internal {
        uint16_t last_emit = 0;
    }

    void init_ir(int out_pin) {
        ir_protocol::init_out_pin(out_pin);
    }

    void emit_car_signal(uint16_t direction_data) {
        // Repeat sends are faster, if we are sending the same data, repeat
        if (internal::last_emit == direction_data) {
            ir_protocol::send_data(DEC_REPEAT_CODE);
        }
        else {
            ir_protocol::send_data(direction_data);
        }
        internal::last_emit = direction_data;
    }
}
