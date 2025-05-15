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
#define FAST_MODE 2

enum Directions {
  Stop = -1,
  Forward = 0,
  Backward = 1,
  Left = 2,
  Right = 3,
};

//#define DEBUG

int currentMode = MEDIUM_MODE;
unsigned long pressTime;

int speedl = 0; int speedr = 0;

int dirR = 0; int dirL = 0;

bool accelerate;

void pinsSetup();
void motorRun(int speedMode);
void setMode(int mode);
void resetCarAction();

//define key, the code can not be changed.
#define IR_UPDATE_TIMEOUT     120
//#define IR_CAR_SPEED          180

u32 currentKeyCode, lastKeyCode;
bool isStopFromIR = false;
u32 lastIRUpdateTime = 0;

void setup() {
  ir_protocol::init_recv_pin(PIN_IRREMOTE_RECV);
  Serial.begin(9600);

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
        motorRun(Directions::Forward);
      } else if (lastKeyCode & IR_FLAG_DOWN) {
        motorRun(Directions::Backward);
      } else if (lastKeyCode & IR_FLAG_LEFT) {
        motorRun(Directions::Left);
      } else if (lastKeyCode & IR_FLAG_RIGHT) {
        motorRun(Directions::Right);
      }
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

void motorRun(int direction) {
  unsigned long max_time = 500;
  unsigned long delta = millis() - pressTime;
  float coef = (float)delta / (float)max_time;

  //speed modes, sets the max speed for the car depending on mode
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

  //the acceleration period, set by comparing time of initial input press and current time
  if (delta < max_time){
    speedr = speedl *= coef;
  }

  if (speedr > 0 && speedr < 90){
    speedr = speedl = 90;
  }

  //increase speed in turns when in slow mode as it requires more power to do them smoothly
  if (currentMode == SLOW_MODE && (direction == Directions::Right || direction == Directions::Left)) {
    speedl = speedr = 150;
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

    case Directions::Left:
    dirL = dirR = 1;
    break;

    case Directions::Right:
    dirL = dirR = 0;
    break;
  }

  speedl = constrain(speedl, 0, 255);
  speedr = constrain(speedr, 0, 255);
  
  if (abs(speedl) < MOTOR_PWM_DEAD && abs(speedr) < MOTOR_PWM_DEAD) {
      speedl = 0;
      speedr = 0;
  }

  if (direction == -1){
    speedl = speedr = 0;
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

  digitalWrite(PIN_DIRECTION_LEFT, dirL);
  digitalWrite(PIN_DIRECTION_RIGHT, dirR);
  analogWrite(PIN_MOTOR_PWM_LEFT, speedl);
  analogWrite(PIN_MOTOR_PWM_RIGHT, speedr);
}

void resetCarAction() {
	motorRun(-1);
}
