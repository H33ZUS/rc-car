#include "ir-emitter.h"
#include "IRLibProtocols.h"

#include <IRLibSendBase.h>
//#include <IRLib_P01_NEC.h>
#include <IRLib_P03_RC5.h>
#include <IRLibCombo.h>

#define IR_PROTOCOL (uint8_t)(RC5)
#define IR_FORWARD  (uint32_t)(1 /*0xFF02FD*/)
#define IR_BACKWARD (uint32_t)(2 /*0xFF9867*/)
#define IR_LEFT     (uint32_t)(3 /*0xFFE01F*/)
#define IR_RIGHT    (uint32_t)(4 /*0xFF906F*/)

namespace ir_emitter {
    namespace internal {
        IRsend sender;

        void emit_car_signal(uint32_t direction_data) {
            internal::sender.send(IR_PROTOCOL, direction_data);
        }
    }
  
  void emit_forward() {
      internal::emit_car_signal(IR_FORWARD);
  }

  void emit_backward() {
      internal::emit_car_signal(IR_BACKWARD);
  }

  void emit_left() {
      internal::emit_car_signal(IR_LEFT);
  }

  void emit_right() {
      internal::emit_car_signal(IR_RIGHT);
  }
}
