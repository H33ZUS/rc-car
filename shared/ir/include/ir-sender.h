#ifndef IR_SENDER_H
#define IR_SENDER_H

#include <stdint.h>

namespace sender {
    void set_send_pin(int send_pin);

    void send(uint16_t data);
}

    #endif // IR_SENDER_H
