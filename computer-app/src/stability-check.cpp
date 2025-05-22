#include "data-bridge.h"
#include "stability-check.h"
#include "network/custom-protocol.h"
#include <math.h>
#include "imgui.h"
#include "timer.h"

bool suspect_tilt;
const char* suspect_tilt_status;
            
namespace accel_stability {
    void stability_check() {
            AccelerometerData accel_data = data_bridge::retreive::accelerometer_data();
            float x_gforce_rounded = roundf(accel_data.x_gforce * 100) / 100;
            float y_gforce_rounded = roundf(accel_data.y_gforce * 100) / 100;
            float z_gforce_rounded = roundf(accel_data.z_gforce * 100) / 100;

            ImGui::Text("X-gForce: %.2f g, Y-gForce: %.2f g, Z-gForce: %.2f g", x_gforce_rounded, y_gforce_rounded, z_gforce_rounded);
        
            static auto stability_check = timer::now();
            if (y_gforce_rounded < -0.15 || y_gforce_rounded > 0.15) {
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

            ImGui::Text("Stability status: %s", suspect_tilt_status);
        }
    }