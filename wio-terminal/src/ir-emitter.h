#ifndef IR_H
#define IR_H

#include <stdint.h>

#include "ir-interface.h"

namespace ir_emitter {

  void init_ir(int out_pin);
  void emit_car_signal(uint16_t direction_data);
}

#endif // IR_H
