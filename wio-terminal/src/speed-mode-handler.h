#ifndef SPEED_MODE_HANDLER_H
#define SPEED_MODE_HANDLER_H
#include <stdint.h>

#include "custom-protocol.h"

namespace speed_mode_handler {

    namespace internal {
        extern SpeedModeData current_mode;
    }

    void process_speed_mode_data(const SpeedModeData speed_mode_data);
}

#endif
