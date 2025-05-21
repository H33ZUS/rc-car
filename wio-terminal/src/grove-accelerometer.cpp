#include <Wire.h>
#include "MMA7660.h"
#include "LIS3DHTR.h"
#include "grove-accelerometer.h"
#include "networking.h"
MMA7660 accelemeter;

namespace grove_accel {
    void initial() {
        accelemeter.init();  
	    Serial.begin(9600);
    }

    void serial_print_accel() {
        int8_t x;
	    int8_t y;
	    int8_t z;
	    float ax,ay,az;
	    accelemeter.getXYZ(&x,&y,&z);
        
	    Serial.print("x = ");
        Serial.println(x); 
        Serial.print("y = ");
        Serial.println(y);   
        Serial.print("z = ");
        Serial.println(z);
        
	    accelemeter.getAcceleration(&ax,&ay,&az);
        Serial.println("acceleration of X/Y/Z: ");
	    Serial.print(ax);
	    Serial.println(" g");
	    Serial.print(ay);
	    Serial.println(" g");
	    Serial.print(az);
	    Serial.println(" g");
	    Serial.println("*************");
	    delay(500);
    }

	//method to collect data to send. The _gforce variables are proccessed to send the corresponding
	//axis' gforce, where the x/y/z sends the signed value/unproccessed data
	grove_accel::Data get_accel_data() {
		grove_accel::Data data = { };
		int8_t x;
	    int8_t y;
	    int8_t z;
		float ax, ay, az;

		accelemeter.getXYZ(&x,&y,&z);
		accelemeter.getAcceleration(&ax,&ay,&az);
		
		data.x_axis = x;
		data.y_axis = y;
		data.z_axis = z;

		data.x_gforce = ax;
		data.y_gforce = ay;
		data.z_gforce = az;
		
		return data;
	}

	//gets the data from the get_accel_data() method to send further via the net::accelerometer::send_data() method
	void send_accel_data() {
		grove_accel::Data data = get_accel_data();
		net::accelerometer::send_data(data);
	}

}
