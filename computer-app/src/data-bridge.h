#ifndef DATA_BRIDGE_H
#define DATA_BRIDGE_H
#include <stdint.h>
#include "network/custom-protocol.h"

namespace data_bridge {
    namespace receive {
        void ultrasonic_data(UltrasonicSensorData d);
    }
    
    namespace retreive {
        UltrasonicSensorData ultrasonic_data();
    }
}


#endif