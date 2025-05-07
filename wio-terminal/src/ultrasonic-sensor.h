#include "Ultrasonic.h"
#include "pins.h"
#include "stdint.h"
#include <list>


#ifndef ULTRASONIC_SENSOR_H
#define ULTRASONIC_SENSOR_H

namespace ultrasonic {

  struct Data{
    uint32_t straight;
    uint32_t left;
    uint32_t right;
  };

  ultrasonic::Data get_data();

  void send_distance();
}




#endif //ULTRASONIC_SENSOR_H
