#include <stdint.h>
#include "network/custom-protocol.h"
#include "data-bridge.h"

static UltrasonicSensorData sensor_data = { };
static AccelerometerData accel_data = { };

namespace data_bridge {
    void receive::ultrasonic_data(UltrasonicSensorData data) {
        sensor_data = data;
    }

    UltrasonicSensorData retreive::ultrasonic_data () {
        return sensor_data;
    }

    void receive::accelerometer_data(AccelerometerData data) {
        accel_data = data;
    }

    AccelerometerData retreive::accelerometer_data () {
        return accel_data;
    }
}