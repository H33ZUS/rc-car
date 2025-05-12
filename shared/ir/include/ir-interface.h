#ifndef IR_INTERFACE_H
#define IR_INTERFACE_H

#include <Arduino.h>
#include <stdint.h>

#include "ir-dec.h"

namespace ir_protocol {
  /*
    Needs to be called in the setup function to initialize pins
  */
  void init_out_pin(int out_pin);
  void init_recv_pin(int recv_pin);

  void send_data(uint16_t data);

  bool decode_data(uint16_t *data);
  void resume_recv();
}

#endif // IR_INTERFACE_H
