#include "Arduino.h"
#define PIN_DIRECTION_LEFT 4
#define PIN_DIRECTION_RIGHT 3
#define PIN_MOTOR_PWM_LEFT 6
#define PIN_MOTOR_PWM_RIGHT 5
#define MOTOR_PWM_DEAD    5

#define MOTOR_DIRECTION 0

String inputStringBLE = "";
bool stringComplete = false;

long baudRate[] = {2400, 9600, 19200, 115200};  
int baudRateCount = sizeof(baudRate) / sizeof(baudRate[0]); 


void motorRun(int speedl, int speedr);

void setup() {

  pinMode(PIN_DIRECTION_LEFT, OUTPUT);
  pinMode(PIN_DIRECTION_RIGHT, OUTPUT);
  pinMode(PIN_MOTOR_PWM_LEFT, OUTPUT);
  pinMode(PIN_MOTOR_PWM_RIGHT, OUTPUT);
   for (int i = 0; i < baudRateCount; i++) {  
    Serial.begin(baudRate[i]);  
    delay(100);  
    Serial.flush();
    Serial.println("AT+NAME=BT05");  
    delay(200);  
    Serial.println("AT+ROLE=0");  
    delay(200);  
    Serial.println("AT+UART=4");  
    delay(200);  
  }  
  
  Serial.begin(115200);  
    
  // reserve 200 bytes for the inputString:  
  inputStringBLE.reserve(200); 

}

void loop() {
  if (stringComplete) {

    Serial.println(inputStringBLE);
  

    char commandChar = inputStringBLE[0];
  
     switch(commandChar){
    case 'F': // forward
      motorRun(130,100); // 30 higher on the left motors so it doesn't drift left
      break;
    case 'B': // backwards
      motorRun(-130,-100); // 30 higher on the left motors so it doesn't drift left
      break;
    case 'R': // right
      motorRun(200,-100);
      break;
    case 'L': // left
       motorRun(-100,200);
      break;
    case 'S': // stop
      digitalWrite(PIN_MOTOR_PWM_LEFT, LOW);
      digitalWrite(PIN_MOTOR_PWM_RIGHT, LOW);
      break;
  }
     stringComplete = false;
    inputStringBLE = "";
  }

}

void serialEvent() {  
  while (Serial.available()) {  
    // get the new byte:  
    char inChar = (char)Serial.read();  
    // add it to the inputString:  
    inputStringBLE += inChar;  
    // if the incoming character is a newline, set a flag so the main loop can  
    // do something about it:  
    if (inChar == '\n') {  
      stringComplete = true;  
    }  
  }  
}

void move(int speedL, int speedR){

  Serial.println(speedL);

  int dirL = (speedL > 0) ? (0 ^ MOTOR_DIRECTION): (1 ^ MOTOR_DIRECTION);
  int dirR = (speedR > 0) ? (1 ^ MOTOR_DIRECTION): (0 ^ MOTOR_DIRECTION);

  speedL = abs(speedL);
  speedR = abs(speedR);

  digitalWrite(PIN_MOTOR_PWM_LEFT, HIGH);
  digitalWrite(PIN_MOTOR_PWM_RIGHT, HIGH);
  analogWrite(PIN_DIRECTION_LEFT, speedL);
  analogWrite(PIN_DIRECTION_RIGHT, speedR);
}

void motorRun(int speedl, int speedr) {
  int dirL = 0, dirR = 0;
  if (speedl > 0) {
    dirL = 0 ^ MOTOR_DIRECTION;
  } else {
    dirL = 1 ^ MOTOR_DIRECTION;
    speedl = -speedl;
  }

  if (speedr > 0) {
    dirR = 1 ^ MOTOR_DIRECTION;
  } else {
    dirR = 0 ^ MOTOR_DIRECTION;
    speedr = -speedr;
  }

  speedl = constrain(speedl, 0, 255);
  speedr = constrain(speedr, 0, 255);

  if (abs(speedl) < MOTOR_PWM_DEAD && abs(speedr) < MOTOR_PWM_DEAD) {
    speedl = 0;
    speedr = 0;
  }
  digitalWrite(PIN_DIRECTION_LEFT, dirL);
  digitalWrite(PIN_DIRECTION_RIGHT, dirR);
  analogWrite(PIN_MOTOR_PWM_LEFT, speedl);
  analogWrite(PIN_MOTOR_PWM_RIGHT, speedr);
}
