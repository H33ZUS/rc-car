#include "Arduino.h"
#include "rpcWiFi.h"

#include "networking.h"
#include "input-handler.h"
#include "ir-emitter.h"
#include "lcd-screen.h"
#include "accelerometer.h"
#include "grove-accelerometer.h"
#include "MMA7660.h"
#include "ultrasonic-sensor.h"
#include "pins.h"

#define WIFI_SSID "Noah's Galaxy S22 Ultra"
#define WIFI_PASSWORD "hejhejhej"

#define UDP_PORT 11000

#define BOOL_TO_STR(x) x ? F("1") : F("0")
#define printX(x) x ? F(accelerometer::returnAccX)
// #define DEBUG

void setup() {
    const int serial_baud = 115200;
    Serial.begin(serial_baud);

    // Initialize wifi and set up udp socket
    net::init(WIFI_SSID, WIFI_PASSWORD, UDP_PORT);
    //accelerometer::initial();
    grove_accel::initial();
    lcd::init_display();

    pinMode(pin::hc_sr04_trig, OUTPUT);
    pinMode(pin::hc_sr04_echo, INPUT);
}

void loop() {
    net::process_incoming_packets();

    #ifdef DEBUG
    lcd::write_label_screen(F("IP Address:"), net::wifi::get_local_ipv4().toString().c_str());
    #endif // DEBUG
    
    input_handler::InputState input_state = input_handler::get_state();

    #ifdef DEBUG
    lcd::write_label_screen(F("Forward:"), BOOL_TO_STR(input_state.forward));
    lcd::write_label_screen(F("Backward:"), BOOL_TO_STR(input_state.backward));
    lcd::write_label_screen(F("Left:"), BOOL_TO_STR(input_state.left));
    lcd::write_label_screen(F("Right:"), BOOL_TO_STR(input_state.right));
    grove_accel::serial_print_accel();
    #endif // DEBUG    

    //method to send acceleration data to computer app continuously
    grove_accel::send_accel_data();

    if (input_state.forward) {
        ir_emitter::emit_forward();
    }
    if (input_state.backward) {
        ir_emitter::emit_backward();
    }
    if (input_state.left) {
        ir_emitter::emit_left();
    }
    if (input_state.right) {
        ir_emitter::emit_right();
    }
   
    int beforeCode = millis();
    //static int last_send = millis();
    //if (millis()-last_send > 100){
    //    last_send = millis();
    //    ultrasonic::send_distance();
    //}
    //int afterCode = millis();
    //Serial.println(afterCode - beforeCode);
    lcd::reset_drawing_offsets();
    yield();
}
