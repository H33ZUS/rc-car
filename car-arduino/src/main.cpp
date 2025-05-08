
#include <IRremote.h>

#include "Arduino.h"

#define PIN_SERVO			2

#define MOTOR_DIRECTION     0 
#define PIN_DIRECTION_LEFT	4
#define PIN_DIRECTION_RIGHT	3
#define PIN_MOTOR_PWM_LEFT	6
#define PIN_MOTOR_PWM_RIGHT	5

#define PIN_SONIC_TRIG		7
#define	PIN_SONIC_ECHO		8

#define PIN_IRREMOTE_RECV	9

#define PIN_SPI_CE			9
#define PIN_SPI_CSN			10
#define PIN_SPI_MOSI		11
#define PIN_SPI_MISO		12
#define PIN_SPI_SCK			13


#define PIN_TRACKING_LEFT	A1
#define PIN_TRACKING_CENTER	A2
#define PIN_TRACKING_RIGHT	A3
#define MOTOR_PWM_DEAD		5

#define SLOW_MODE 0
#define MEDIUM_MODE 1
#define FAST_MODE 2

int currentMode = MEDIUM_MODE;
unsigned long pressTime;

int speedl = 0; int speedr = 0;

int dirR = 0; int dirL = 0;


void pinsSetup();
void motorRun(int speedMode);
void setMode(int mode);
void resetCarAction();


//define key, the code can not be changed.
#define IR_REMOTE_KEYCODE_UP      0xFF02FD
#define IR_REMOTE_KEYCODE_DOWN    0xFF9867
#define IR_REMOTE_KEYCODE_LEFT    0xFFE01F
#define IR_REMOTE_KEYCODE_RIGHT   0xFF906F
#define IR_REMOTE_KEYCODE_MODE    0xFFA857

#define IR_UPDATE_TIMEOUT     120
//#define IR_CAR_SPEED          180

IRrecv irrecv(PIN_IRREMOTE_RECV);
decode_results results;
u32 currentKeyCode, lastKeyCode;
bool isStopFromIR = false;
u32 lastIRUpdateTime = 0;

void setup() {
  Serial.begin(9600);
  irrecv.enableIRIn(); // Start the receiver
  pinsSetup(); // Initialize pins
}

void loop() {
  if (irrecv.decode(&results)) {
    //Serial.print("Decode data: ");
    //Serial.println(results.value);
    isStopFromIR = false;
    currentKeyCode = results.value;
    if (currentKeyCode != 0xFFFFFFFF) {
      lastKeyCode = currentKeyCode;
    }
    //Records the time that an input was given, where '4294967295' is the data that gets sent if
    //an input is held in. An integer will be sent at the intitial press that corresponds to an inputted direction
    //that is different from the '4294967295'.
    if (currentKeyCode != 4294967295) {
      pressTime = millis();
      Serial.print("Time: ");
      Serial.println(pressTime);
    }

    switch (lastKeyCode) {
      case IR_REMOTE_KEYCODE_UP:
        motorRun(0); //move forward
        break;
      case IR_REMOTE_KEYCODE_DOWN:
        motorRun(1); //move back
        break;
      case IR_REMOTE_KEYCODE_LEFT:
        motorRun(2); //move left
        break;
      case IR_REMOTE_KEYCODE_RIGHT:
        motorRun(3);  //turn right
        break;
      case IR_REMOTE_KEYCODE_MODE: //switch mode
        if (currentMode == SLOW_MODE){
            Serial.println("Mode: Medium.");
          setMode(MEDIUM_MODE);
        } else if ( currentMode == MEDIUM_MODE){
          Serial.println("Mode: Fast.");
          setMode(FAST_MODE);
        } else {
          Serial.println("Mode: Slow.");
          setMode(SLOW_MODE);
        }  
        break;
    }
    irrecv.resume(); // receive the next value
    lastIRUpdateTime = millis(); //write down current time
  }
  else {
    if (millis() - lastIRUpdateTime > IR_UPDATE_TIMEOUT) {
      if (!isStopFromIR) {
        isStopFromIR = true;
        motorRun(-1);
      }
      lastIRUpdateTime = millis();
    }


}
}
void setMode(int mode){
  currentMode = mode;
}

void pinsSetup() {
	pinMode(PIN_DIRECTION_LEFT, OUTPUT);
	pinMode(PIN_MOTOR_PWM_LEFT, OUTPUT);
	pinMode(PIN_DIRECTION_RIGHT, OUTPUT);
	pinMode(PIN_MOTOR_PWM_RIGHT, OUTPUT);

	pinMode(PIN_SONIC_TRIG, OUTPUT);// set trigPin to output mode
	pinMode(PIN_SONIC_ECHO, INPUT); // set echoPin to input mode

	pinMode(PIN_TRACKING_LEFT, INPUT);  
	pinMode(PIN_TRACKING_RIGHT, INPUT); 
	pinMode(PIN_TRACKING_CENTER, INPUT); 

}

void motorRun(int direction) {
  unsigned long max_time = 1000;
  unsigned long delta = millis() - pressTime;
  float coef = (float)delta / (float)max_time;

  switch (currentMode){
    case SLOW_MODE:
      speedl = speedr = 90;

      break;

    case MEDIUM_MODE:

    speedl = speedr = 150;

      break;

    case FAST_MODE:
    speedl = speedr = 254;

      break;
  }

  switch (direction){
    case -1:

    speedl = speedr = 0;
    break;

    case 0:
    if (delta < max_time){
      speedr = speedl *= coef;
    }

    if (speedr > 0 && speedr < 90){
      speedr = speedl = 90;
    }
    dirL = 0; dirR = 1;
    break;

    case 1:
    if (delta < max_time){
      speedl = speedr = (speedr * coef) - 255;
    }

    if (speedr >= -255 && speedr < -175){
      speedl = speedr = -175;
    }
    dirL = 1; dirR = 0;
    break;

    case 2:

    if (delta < max_time){
      speedl = (speedl * coef) -255;
      speedr *= coef;
    }

    if (speedr > 0 && speedr < 90){
      speedr = 90;
    }

    if (speedl >= -255 && speedl < -175){
      speedl = -175;
    }
    dirL = 1; dirR = 1;
    break;

    case 3:

    if (delta < max_time){
      speedr = (speedr * coef) -255;
      speedl *= coef;
    }

    if (speedl > 0 && speedl < 90){
      speedl = 90;
    }

    if (speedr >= -255 && speedr < -175){
      speedr = -175;
    }
    dirL = 0; dirR = 0;
    break;
  }
  
  speedl = constrain(speedl, -255, 255);
  speedr = constrain(speedr, -255, 255);
  
  
  if (abs(speedl) < MOTOR_PWM_DEAD && abs(speedr) < MOTOR_PWM_DEAD) {
      speedl = 0;
      speedr = 0;
  }

  digitalWrite(PIN_DIRECTION_LEFT, dirL);
  digitalWrite(PIN_DIRECTION_RIGHT, dirR);
  analogWrite(PIN_MOTOR_PWM_LEFT, speedl);
  analogWrite(PIN_MOTOR_PWM_RIGHT, speedr);

}


void resetCarAction() {
	motorRun(-1);
}
