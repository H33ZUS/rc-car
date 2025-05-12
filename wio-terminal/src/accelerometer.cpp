#include"LIS3DHTR.h"
LIS3DHTR<TwoWire> lis;

namespace accelerometer {

  void initial() {
  Serial.begin(115200);
  lis.begin(Wire1);

  if (!lis) {
    Serial.println("ERROR");
    while(1);
  }
  lis.setOutputDataRate(LIS3DHTR_DATARATE_25HZ); //Data output rate
  lis.setFullScaleRange(LIS3DHTR_RANGE_2G); //Scale range set to 2g
  }

  void printAccVal() {
      float x_values, y_values, z_values;
  x_values = lis.getAccelerationX();
  y_values = lis.getAccelerationY();
  z_values = lis.getAccelerationZ();
  //acc_values = lis.getAcceleration(x_values, y_values, z_values);

  Serial.print("X: "); Serial.print(x_values);
  Serial.print(" Y: "); Serial.print(y_values);
  Serial.print(" Z: "); Serial.print(z_values);
  Serial.println();
  delay(150);

  }

  void printAcc() {
    float x, y, z;

    x = y = z = 0.0;

    lis.getAcceleration(&x, &y, &z);

    int x_value = x * 25;

    Serial.printf("X: %f Y: %f Z: %f\n", x, y, z);
    delay(150);
  }

  void printAccX() {
    int range = 25;
    float x = lis.getAccelerationX();

    int x_value = x * range;

    Serial.printf("X_value: %d X: %f\n", x_value, x);

    delay(50);
  }
}