#include "Arduino.h"

#include "ir-dec.h"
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
#define FAST_MODE 2

#define SLOW_SPEED 100
#define MEDIUM_SPEED 150
#define FAST_SPEED 254

enum Directions {
  Stop = -1,
  Forward = 0,
  Backward = 1,
  Left = 2,
  Right = 3,
  ForwardLeft = 4,
  ForwardRight = 5,
  BackwardLeft = 6,
  BackwardRight = 7,
};

//#define DEBUG

int currentMode = MEDIUM_MODE;
unsigned long pressTime;

int speedl = 0; int speedr = 0;

int dirR = 0; int dirL = 0;

bool accelerate;

void pinsSetup();
void motorRun(int direction);
void applyMotorRun(int speedR, int speedl, int8_t dirL, int8_t dirR);
void setMode(int mode);
void resetCarAction();

#define IR_UPDATE_TIMEOUT     120
#define IR_CAR_SPEED          180

u32 currentKeyCode, lastKeyCode;
bool isStopFromIR = false;
u32 lastIRUpdateTime = 0;

void setup() {
  ir_protocol::init_recv_pin(PIN_IRREMOTE_RECV);
  Serial.begin(9600);

  pinsSetup(); // Initialize pins
}

Directions determineDirection(int lastKeyCode) {
    if (lastKeyCode & IR_FLAG_FORWARD) {
        if (lastKeyCode & IR_FLAG_RIGHT) {
            return Directions::ForwardRight;
        } else if (lastKeyCode & IR_FLAG_LEFT) {
            return Directions::ForwardLeft;
        } else {
            return Directions::Forward;
        }
    } else if (lastKeyCode & IR_FLAG_DOWN) {
        if (lastKeyCode & IR_FLAG_RIGHT) {
            return Directions::BackwardRight;
        } else if (lastKeyCode & IR_FLAG_LEFT) {
            return Directions::BackwardLeft;
        } else {
            return Directions::Backward;
        }
    } else if (lastKeyCode & IR_FLAG_LEFT) {
        return Directions::Left;
    } else if (lastKeyCode & IR_FLAG_RIGHT) {
        return Directions::Right;
    }
    return Directions::Stop;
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
      motorRun(determineDirection(lastKeyCode));
    }

    ir_protocol::resume_recv(); // Receive the next value

    lastIRUpdateTime = millis(); //write down current time
  }
  else {
    if (millis() - lastIRUpdateTime > IR_UPDATE_TIMEOUT) {
      if (!isStopFromIR) {
        isStopFromIR = true;
        motorRun(Directions::Stop);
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

int getSpeedForMode(int mode) {
  switch (mode) {
    case SLOW_MODE:
      return SLOW_SPEED;
    case MEDIUM_MODE:
      return MEDIUM_SPEED;
    case FAST_MODE:
      return FAST_SPEED;
    default:
      Serial.print("Invalid mode passed to getSpeedForMode. Value: ");
      Serial.println(mode);
      return 0;
  }
}

void applySmoothedAcceleration(int &speedr, int &speedl) {
  // The amount of ms before reaching top speed
  static const unsigned long max_time = 500;
  // Total time that the keypress was held
  const unsigned long delta = millis() - pressTime;
  // Calculates the % of target force that should be applied
  const float coef = (float)delta / (float)max_time;
  
  //the acceleration period, set by comparing time of initial input press and current time
  if (delta < max_time){
    speedr = speedl *= coef;
  }

  // If the speed is too low the car won't move
  if (speedr > 0 && speedr < SLOW_SPEED){
    speedr = speedl = SLOW_SPEED;
  }
}

void motorRun(int direction) {
  //speed modes, sets the max speed for the car depending on mode
  speedl = speedr = getSpeedForMode(currentMode);

  // Smoothes out acceleration when 
  applySmoothedAcceleration(speedr, speedl);

  //increase speed in turns when in slow mode as it requires more power to do them smoothly
  if (currentMode == SLOW_MODE && (direction == Directions::Right || direction == Directions::Left)) {
    speedl = speedr = MEDIUM_SPEED;
  }

  //directional assignments, dirL = 0 means left wheels forward, dirR = 0 means right wheels backward,
  //dirL = 1 and dirR = 1 means the reverse direction
  switch (direction){
    case Directions::Stop:
    //stops the car, no dirL/R needed
    speedl = speedr = 0;
    break;

    case Directions::Forward:
    dirL = 0, dirR = 1;
    break;

    case Directions::Backward:
    dirL = 1, dirR = 0;
    break;

    case Directions::BackwardLeft:
    case Directions::ForwardLeft:
    case Directions::Left:
    dirL = dirR = 1;
    break;

    case Directions::BackwardRight:
    case Directions::ForwardRight:
    case Directions::Right:
    dirL = dirR = 0;
    break;
  }

  //print speeds for debugging
  #ifdef DEBUG
  Serial.print(speedl);
  Serial.print(" : ");
  Serial.print(speedr);
  Serial.print(" : ");
  Serial.print(dirL);
  Serial.print(" : ");
  Serial.println(dirR);
  #endif //DEBUG

  applyMotorRun(speedr, speedl, dirL, dirR);
}

// Applies the values to the motors with some sanity checks
void applyMotorRun(int speedR, int speedl, int8_t dirL, int8_t dirR) {
  // Threshold for too low power to have any effect
  if (speedl < MOTOR_PWM_DEAD && speedr < MOTOR_PWM_DEAD) {
      speedl = 0;
      speedr = 0;
  }

  // The motors only go from 0-255
  speedl = constrain(speedl, 0, 255);
  speedr = constrain(speedr, 0, 255);

  // Set direction
  digitalWrite(PIN_DIRECTION_LEFT, dirL);
  digitalWrite(PIN_DIRECTION_RIGHT, dirR);

  // Write motor speed 
  analogWrite(PIN_MOTOR_PWM_LEFT, speedl);
  analogWrite(PIN_MOTOR_PWM_RIGHT, speedr);
}

void resetCarAction() {
	motorRun(Directions::Stop);
}
