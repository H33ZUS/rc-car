#ifndef IR_INTERFACE_H
#define IR_INTERFACE_H

#include <Arduino.h>
#include <stdint.h>

#include "ir-dec.h"

namespace ir_protocol {
  /*
    Init functions need to be called in the setup function to initialize pins
    You only need to initialize the out pin if you are sending and the recv pin if -
    you are receiving data
  */
  // Configures the out pin for sending data  
  void init_out_pin(int out_pin);

  // Configures recv pin for receiving data
  void init_recv_pin(int recv_pin);

  // Emits ir data over the configured out pin
  void send_data(uint16_t data);

  // Decodes data that has been sent to the ir receiver (recv pin)
  bool decode_data(uint16_t *data);

  // Continue decoding the next data
  void resume_recv();
}

#endif // IR_INTERFACE_H
