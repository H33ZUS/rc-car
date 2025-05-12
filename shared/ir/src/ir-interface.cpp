#include "../include/ir-interface.h"
#include "../include/ir-sender.h"
#include "../include/ir-decoder.h"

namespace ir_protocol {
  namespace internal {
    static int recv_pin = 0;
    static int out_pin = 0;
  }
  
  /*
    Needs to be called in the setup function to initialize pins
  */
  void init_out_pin(int out_pin) {
    internal::out_pin = 0;
    sender::set_send_pin(out_pin);
  }

  void init_recv_pin(int recv_pin) {
    internal::recv_pin = recv_pin;    
    decoder::set_ir_pin(recv_pin);
    decoder::enable_ir_in();
  }

  void send_data(uint16_t data) {
    // Uses highly Wio terminal specific code
    sender::send(data);
  }

  bool decode_data(uint16_t *data) {
    if (!data)
      return false;

    if (!internal::recv_pin)
      return false;

    decode_results results = { };
    if (decoder::decode(&results)) {
      *data = results.value;
      return true;
    } else {
      *data = 0;
      return false;
    }
  }

  void resume_recv() {
    decoder::resume();
  }
}
