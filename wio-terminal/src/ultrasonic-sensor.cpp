#include "Arduino.h"
#include "Ultrasonic.h"
#include "stdint.h"
#include "ultrasonic-sensor.h"
#include "networking.h"

namespace ultrasonic {

    namespace internal {

        Ultrasonic left_sensor(pin::ultrasonic_left);
        Ultrasonic right_sensor(pin::ultrasonic_right);
        //straight sensor
        const int trig = pin::hc_sr04_trig;
        const int echo = pin::hc_sr04_echo;

        uint32_t get_distance(Ultrasonic sensor) {
            return sensor.MeasureInCentimeters();
        }

        uint32_t get_distance(int trig, int echo) {
            uint32_t distance;

            digitalWrite(trig, LOW);
            delayMicroseconds(2);
            digitalWrite(trig, HIGH);
            delayMicroseconds(10);
            digitalWrite(trig, LOW);

            int duration = pulseIn(echo, HIGH);
            //the 0.01715 comes from the speed of sound 0.0343 divided by twi as it has to travel to the object and back.
            distance = (duration*.01715);
            return distance;
        }
    }

    ultrasonic::Data get_data() {
      ultrasonic::Data data = { };
      data.straight = internal::get_distance(internal::trig, internal::echo);
      data.left  = internal::get_distance(internal::left_sensor);
      data.right = internal::get_distance(internal::right_sensor);
      return data;
    }

    void send_distance() {
        ultrasonic::Data data = get_data();
        data.left = constrain(data.left, 0, 500);
        data.right = constrain(data.right, 0, 500);
        data.straight = constrain(data.straight, 0, 500);
        net::sensor::send_data(data);
    }
}
