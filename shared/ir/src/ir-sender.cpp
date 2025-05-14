/*
  Most of the code is heavily inspired from Arduino's IRLib library
*/
#include "Arduino.h"

#ifdef WIO_TERMINAL
#define INCLUDE_SEND_LOGIC
#endif

#ifdef WIO_TERMINAL
#include "IRLibSAMD51.h"
#endif 

#include <stdint.h>
#include "../include/ir-dec.h"

#define TOPBIT 0x80000000


#ifdef INCLUDE_SEND_LOGIC
namespace sender {
    namespace internal {
      static int send_pin = 0;
      static bool IRLib_didIROut = false;
      static uint32_t extent = 0;

      void enableIROut(uint8_t khz) {
        // Disable the Timer2 Interrupt (which is used for receiving IR)
       internal::IRLib_didIROut=true; //Tell the receiver we probably trashed his timer settings
       IR_RECV_DISABLE_INTR; //Timer2 Overflow Interrupt    
       pinMode(internal::send_pin, OUTPUT);  
       digitalWrite(internal::send_pin, LOW); // When not sending PWM, we want it low    
       IR_SEND_CONFIG_KHZ(khz);
      }

      // void IRsendBase() {
      //  pinMode(internal::send_pin, OUTPUT);  
      //  digitalWrite(internal::send_pin, LOW); // When not sending PWM, we want it low    
      // }

      //The Arduino built in function delayMicroseconds has limits we wish to exceed
      //Therefore we have created this alternative
      void  IRLibDelayUSecs(uint16_t time) {
        if(time){if(time>16000) {delayMicroseconds(time % 1000); delay(time/1000); } else delayMicroseconds(time);};
      }

      void mark(uint16_t time) {
       IR_SEND_PWM_START;
       IR_SEND_MARK_TIME(time);
      }

      void space(uint16_t time) {
       IR_SEND_PWM_STOP;
       IRLibDelayUSecs(time);
      }
    }

    void set_send_pin(int send_pin) {
      internal::send_pin = send_pin;
    }

    void send(uint16_t data) {
      const int ir_freq = 38;
      internal::enableIROut(ir_freq);

      if (data == DEC_REPEAT_CODE) {
        internal::mark (DEC_HDR_MARK); internal::space(DEC_RPT_SPACE); internal::mark(DEC_BIT_MARK); internal::space(572); delay(4);//actually 97572us
        return; 
      }

      internal::mark(DEC_HDR_MARK);
      internal::space(DEC_HDR_SPACE);

      for (unsigned long mask = 1UL << (DEC_BITS - 1); mask; mask >>= 1) {
        if (data & mask) {
          internal::mark(DEC_BIT_MARK);
          internal::space(DEC_ONE_SPACE);
        } else {
          internal::mark(DEC_BIT_MARK);
          internal::space(DEC_ZERO_SPACE);
        }
      }

      internal::mark(DEC_BIT_MARK);
      internal::space(0);
    }

}
#endif
