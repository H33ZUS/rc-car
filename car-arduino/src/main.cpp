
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

int speedl; int speedr;


void pinsSetup();
void motorRun(int speedl, int speedr);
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
        motorRun(1, 1); //move forward
        break;
      case IR_REMOTE_KEYCODE_DOWN:
        motorRun(-1,-1); //move back
        break;
      case IR_REMOTE_KEYCODE_LEFT:
        motorRun(-1, 1); //move left
        break;
      case IR_REMOTE_KEYCODE_RIGHT:
        motorRun(1, -1);  //turn right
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
        motorRun(0, 0);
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

void motorRun(int directionl, int directionr) {
  int dirL = 0, dirR = 0;

  switch (currentMode){
      case SLOW_MODE:
        speedl = speedr = 90;
        //speedr = 90;

        if (directionl == 0) {
          speedl = 0;
        }
          if (directionr == 0) {
          speedr = 0;
        }
        break;

      case MEDIUM_MODE:

      speedl = 150;
      speedr = 150;

      if (directionl == 0) {
        speedl = 0;
      }

      if(directionr == 0) {
        speedr = 0;
      }
        break;

      case FAST_MODE:
      speedl = 254;
      speedr = 254;

      if (directionl == 0) {
        speedl = 0;
      }    
    
      if(directionr == 0) {
        speedr = 0;
      }
        break;
    }

  unsigned long max_time = 1000;
  unsigned long delta = millis() - pressTime;
  float coef = (float)delta / (float)max_time;

  float test;

  if (delta < max_time){
    if (directionr > 0){
      speedr *= coef;
    }
    else if (directionr < 0) {
      test = speedl * coef;
      speedr = test - 255;
    }
    if (directionl > 0){
      speedl *= coef;
    }
    else if (directionl < 0) {
      test = speedl * coef;;
      speedl = test - 255;
    } 
  }

  if (speedl >= -255 && speedl < -175){
    speedl = -175;
  }

  else if (speedl > 0 && speedl < 90){
    speedl = 90;
  }

  if (speedr >= -255 && speedr < -175){
    speedr = -175;
  }

  else if (speedr > 0 && speedr < 90){
    speedr = 90;
  }

  if (coef >= 1.0 && directionl < 0){
    speedl = speedl - 255;
  }

  if (coef >= 1.0 && directionr < 0){
    speedr = speedr - 255;
  }

  /*
  Serial.print(speedl);
  Serial.print(" : ");
  Serial.print(speedr);
  Serial.print(" : ");
  Serial.print(delta);
  Serial.print(" : ");
  Serial.print(coef);
  Serial.print(" : ");
  Serial.print(test);
  Serial.print(" : ");
  Serial.print(directionl);
  Serial.print(" : ");
  Serial.println(directionr);
  */

  speedl = constrain(speedl, -255, 255);
  speedr = constrain(speedr, -255, 255);
  
  
  if (abs(speedl) < MOTOR_PWM_DEAD && abs(speedr) < MOTOR_PWM_DEAD) {
      speedl = 0;
      speedr = 0;
  }

  if (speedl >= 0) {
    dirL = 0 ^ MOTOR_DIRECTION;
} else {
    dirL = 1 ^ MOTOR_DIRECTION;
    //speedl = -speedl;
}

if (speedr >= 0) {
    dirR = 1 ^ MOTOR_DIRECTION;
} else {
    dirR = 0 ^ MOTOR_DIRECTION;
    //speedr = -speedr; //* 0.95;
}


  digitalWrite(PIN_DIRECTION_LEFT, dirL);
  digitalWrite(PIN_DIRECTION_RIGHT, dirR);
  analogWrite(PIN_MOTOR_PWM_LEFT, speedl);
  analogWrite(PIN_MOTOR_PWM_RIGHT, speedr);


}


void resetCarAction() {
	motorRun(0, 0);
}
