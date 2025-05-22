#include "data-bridge.h"
#include "stability-check.h"
#include "network/custom-protocol.h"
#include "timer.h"

bool suspect_tilt;
const char* suspect_tilt_status;
            
namespace accel_stability {

    const char* stability_check() {
            static auto stability_check = timer::now();
            if (return_axis_gforce('y') < -0.15 || return_axis_gforce('y') > 0.15) {
                if (timer::duration_millis(stability_check, timer::now()) > 1000) {
                    suspect_tilt = true;
                }
            }
            else {
                suspect_tilt = false;
            }

            if (suspect_tilt == true) {
                suspect_tilt_status = "Bad Stability";
            }
            else {
                suspect_tilt_status = "Ok Stability";
            }

            return suspect_tilt_status;
        }

    float return_axis_gforce(char axis) {
        AccelerometerData accel_data = data_bridge::retreive::accelerometer_data();

        float x_gforce_rounded = roundf(accel_data.x_gforce * 100) / 100;
        float y_gforce_rounded = roundf(accel_data.y_gforce * 100) / 100;
        float z_gforce_rounded = roundf(accel_data.z_gforce * 100) / 100;

        switch (axis) {
            case 'x':
            return x_gforce_rounded;
            break;

            case 'y':
            return y_gforce_rounded;
            break;

            case 'z':
            return z_gforce_rounded;
            break;
        }
    
    return 0.0;        
    
    }
        
}