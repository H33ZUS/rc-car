#include "Arduino.h"

#include "ir-interface.h"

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
#define FAST_MODE 3

int currentMode = MEDIUM_MODE;

void pinsSetup();
void motorRun(int speedl, int speedr);
void setMode(int mode);
void resetCarAction();


//define key, the code can not be changed.
#define IR_UPDATE_TIMEOUT     120
#define IR_CAR_SPEED          180

u32 currentKeyCode, lastKeyCode;
bool isStopFromIR = false;
u32 lastIRUpdateTime = 0;

void setup() {
  ir_protocol::init_recv_pin(PIN_IRREMOTE_RECV);
  pinsSetup(); // Initialize pins
}

void loop() {
  uint16_t data = 0;
  if (ir_protocol::decode_data(&data)) {
    isStopFromIR = false;
    currentKeyCode = data;

    // Repeat codes are just a shorthand for prev signal
    if (currentKeyCode != DEC_REPEAT_CODE) {
      lastKeyCode = currentKeyCode;
    }

    // If the mode bit is set then we are just adjusting speed mode
    if (lastKeyCode & IR_FLAG_MODE) {
      if (lastKeyCode & IR_FLAG_SLOW) {
        setMode(SLOW_MODE);
      } else if (lastKeyCode & IR_FLAG_MEDIUM) {
        setMode(MEDIUM_MODE);
      } else if (lastKeyCode & IR_FLAG_FAST) {
        setMode(FAST_MODE);
      }
    } else {
      if (lastKeyCode & IR_FLAG_FORWARD) {
        motorRun(1,1);
      } else if (lastKeyCode & IR_FLAG_DOWN) {
        motorRun(-1,-1);
      } else if (lastKeyCode & IR_FLAG_LEFT) {
        motorRun(-1, 1);
      } else if (lastKeyCode & IR_FLAG_RIGHT) {
        motorRun(1, -1);
      }
    }

    ir_protocol::resume_recv(); // Receive the next value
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
  int speedl = 0, speedr = 0;

 
  switch (currentMode){
      case SLOW_MODE:
        speedl = (directionl * 90) * 1.3;
        speedr = directionr * 90;
        break;
      case MEDIUM_MODE:
        speedl = (directionl * 130) * 1.17;
        speedr = directionr * 130;
        break;
      case FAST_MODE:
        speedl = directionl * 255;
        speedr = directionr * 255;
  }

  if (speedl >= 0) {
      dirL = 0 ^ MOTOR_DIRECTION;
  } else {
      dirL = 1 ^ MOTOR_DIRECTION;
      speedl = -speedl;
  }

  if (speedr >= 0) {
      dirR = 1 ^ MOTOR_DIRECTION;
  } else {
      dirR = 0 ^ MOTOR_DIRECTION;
      speedr = -speedr * 0.95;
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
	motorRun(0, 0);
}
