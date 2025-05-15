#include "speed-mode-handler.h"
#include "custom-protocol.h"
#include "ir-interface.h"

namespace speed_mode_handler {
    
    namespace internal {
        SpeedModeData current_mode = SpeedModeData::Medium;
    }

    void process_speed_mode_data(const SpeedModeData speed_mode_data) {
        internal::current_mode = speed_mode_data;

        uint16_t data = 0;

        // set mode bit
        data |= IR_FLAG_MODE;

        switch (speed_mode_data) {
            case SpeedModeData::Slow:
            data |= IR_FLAG_SLOW;
            break;
            case SpeedModeData::Medium:
            data |= IR_FLAG_MEDIUM;
            break;
            case SpeedModeData::Fast:
            data |= IR_FLAG_FAST;
            break;
        }
        ir_protocol::send_data(data);
    }
}