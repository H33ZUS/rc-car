#ifndef STABILITY_CHECK_H
#define STABILITY_CHECK_H
#include <math.h>

namespace accel_stability {

    const char* stability_check();
    float return_axis_gforce(char axis);
}

#endif // STABILITY_CHECK_H