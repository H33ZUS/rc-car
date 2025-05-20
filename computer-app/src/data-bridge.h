#ifndef DATA_BRIDGE_H
#define DATA_BRIDGE_H
#include <stdint.h>
#include "network/custom-protocol.h"

namespace data_bridge {
    namespace receive {
        void ultrasonic_data(UltrasonicSensorData d);
        void accelerometer_data(AccelerometerData data);
        void dbm_data(WifiData data);
    }
    
    namespace retreive {
        UltrasonicSensorData ultrasonic_data();
        AccelerometerData accelerometer_data();
        WifiData dbm_data();
    }
}


#endif