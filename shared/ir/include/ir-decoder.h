#ifndef IR_DECODER_H
#define IR_DECODER_H

#include "ir-remote.h"

namespace decoder {
  void  enable_ir_in();
  void  set_ir_pin(int recv_pin);
  bool  decode(decode_results *results);
  void  resume();
}

#endif
