#ifndef IR_DEC_H
#define IR_DEC_H

// Shared defines for car-arduino and wio-terminal
// Car-arduino decodes, wio-terminal sends
// Make sure to recompile both projects if you change anything in here

// The protocol uses 1 bit for its header.
// Available bits to send is always (DEC_BITS - 1)
#define DEC_BITS 6
#define DEC_HDR_MARK (564 * 6)
#define DEC_HDR_SPACE (564 * 3)
#define DEC_BIT_MARK  (564)
#define DEC_ONE_SPACE (564 * 3)
#define DEC_ZERO_SPACE (564)
#define DEC_RPT_SPACE  (564 * 4)

// Arbitrary repeat code, its just a number to signal repeat, not sent over ir
#define DEC_REPEAT_CODE 0xFFFF

// We set specific bits based on what input is held. 
#define IR_FLAG_FORWARD           (1 << 0)
#define IR_FLAG_DOWN              (1 << 1)
#define IR_FLAG_LEFT              (1 << 2)
#define IR_FLAG_RIGHT             (1 << 3)

// To change speed mode we set the MODE bit and one of the flags below 
// This is so that we can 'toggle' between sending input and speed mode
#define IR_FLAG_MODE              (1 << 4)
#define IR_FLAG_SLOW              (1 << 0)
#define IR_FLAG_MEDIUM            (1 << 1)
#define IR_FLAG_FAST              (1 << 2)

#endif
