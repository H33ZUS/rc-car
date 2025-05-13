#include "../include/ir-remote.h"
#include "../include/ir-decoder.h"

#include "../include/ir-dec.h"

#ifndef WIO_TERMINAL
#define INCLUDE_DECODER_CODE
#endif

// All credit goes to: https://github.com/Arduino-IRremote/Arduino-IRremote/tree/v2.4.0
 
#ifdef INCLUDE_DECODER_CODE
namespace decoder {
	// Our version of the NEC protocol with shorter timings
	bool decode_dec(decode_results *results)
	{
		long  data   = 0;  // We decode in to here; Start with nothing
		int   offset = 1;  // Index in to results; The first entry is part of the header

		// Check header "mark"
		if (!MATCH_MARK(results->rawbuf[offset], DEC_HDR_MARK))  return false ;
		offset++;

		// Check for repeat, NEC uses 4 len repeats
		if ( (irparams.rawlen == 4)
		    && MATCH_SPACE(results->rawbuf[offset  ], DEC_RPT_SPACE)
		    && MATCH_MARK (results->rawbuf[offset+1], DEC_BIT_MARK )
		   ) {
			results->bits        = 0;
			results->value       = DEC_REPEAT_CODE;
			return true;
		}

		// Check we have enough data
		if (irparams.rawlen < (2 * DEC_BITS) + 4)  return false ;

		// Check header "space"
		if (!MATCH_SPACE(results->rawbuf[offset], DEC_HDR_SPACE))  return false ;
		offset++;

		// Build the data
		for (int i = 0;  i < DEC_BITS;  i++) {
			// Check data "mark"
			if (!MATCH_MARK(results->rawbuf[offset], DEC_BIT_MARK))  return false ;
			offset++;
	        // Suppend this bit
			if      (MATCH_SPACE(results->rawbuf[offset], DEC_ONE_SPACE ))  data = (data << 1) | 1 ;
			else if (MATCH_SPACE(results->rawbuf[offset], DEC_ZERO_SPACE))  data = (data << 1) | 0 ;
			else                                                            return false ;
			offset++;
		}

		// Success
		results->bits        = DEC_BITS;
		results->value       = data;

		return true;
	}

	// Sets the len to 0 so the buffer is interpreted as empty
	void resume()
	{
		irparams.rcvstate = STATE_IDLE;
		irparams.rawlen = 0;
	}

	// Decodes the received IR message
	// Returns 0 if no data ready, 1 if data ready.
	// Results of decoding are stored in results
	bool decode(decode_results *results)
	{
		results->rawbuf   = irparams.rawbuf;
		results->rawlen   = irparams.rawlen;

		results->overflow = irparams.overflow;

		if (irparams.rcvstate != STATE_STOP)
			return false;

		if (decode_dec(results))
			return true;

		// Throw away and start over
		resume();
		return false;
	}


	void set_ir_pin(int recv_pin) {
		irparams.rcvstate = STATE_IDLE;
		irparams.recvpin = recv_pin;
	}

	// initialization
	void enable_ir_in()
	{
		// Interrupt Service Routine - Fires every 50uS
		cli();

		// Setup pulse clock timer interrupt
		// Prescale /8 (16M/8 = 0.5 microseconds per tick)
		// Therefore, the timer interval can range from 0.5 to 128 microseconds
		// Depending on the reset value (255 to 0)
		TIMER_CONFIG_NORMAL();

		// Timer2 Overflow Interrupt Enable
		TIMER_ENABLE_INTR;

		TIMER_RESET;

		sei();  // enable interrupts

		// Initialize state machine variables
		irparams.rcvstate = STATE_IDLE;
		irparams.rawlen = 0;

		// Set up recv pin
		pinMode(irparams.recvpin, INPUT);
	}
}

#endif 
