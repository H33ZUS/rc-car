#include "Arduino.h"
#include "rpcWiFi.h"
#include "variant.h"
#include"TFT_eSPI.h"

#include "ir-emitter.h"

#include "networking.h"
#include "input-handler.h"
#include "lcd-screen.h"
#include "accelerometer.h"
#include "grove-accelerometer.h"
#include "MMA7660.h"
#include "ultrasonic-sensor.h"
#include "pins.h"

TFT_eSPI tft;

static lcd::connection connection;

#define WIFI_SSID ""
#define WIFI_PASSWORD ""

#define UDP_PORT 11000

#define BOOL_TO_STR(x) x ? F("1") : F("0")
#define printX(x) x ? F(accelerometer::returnAccX)
// #define DEBUG

void setup() {
    const int serial_baud = 115200;
    Serial.begin(serial_baud);

    // Initialize wifi and set up udp socket
    net::init(WIFI_SSID, WIFI_PASSWORD, UDP_PORT);
    grove_accel::initial();
    lcd::init_display();
    ir_emitter::init_ir(WIO_IR);

    pinMode(pin::hc_sr04_trig, OUTPUT);
    pinMode(pin::hc_sr04_echo, INPUT);
}

void loop() {
    net::process_incoming_packets();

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
    #endif // DEBUG

    static bool prev_state = false;
    bool is_connected = (millis() - net::heartbeat::get_last_heartbeat()) < 1000;

    if (is_connected != prev_state && !is_connected) { // Lost connection
        input_handler::clear_input();
        net::auth::set_unauthenticated();
    }

    // When did we send the last time
    static unsigned long last_ir_send = 0;
    // ms between ir emits
    static const unsigned long ir_send_spacing = 12;

    // Delay so the receiver can decode reliably
    // Sending back-to-back leads to invalid decoding, receiver can't keep up
    if ((millis() - last_ir_send) > ir_send_spacing) {
        uint16_t data = 0;
        if (input_state.forward) data |= IR_FLAG_FORWARD;
        if (input_state.backward) data |= IR_FLAG_DOWN;
        if (input_state.left) data |= IR_FLAG_LEFT;
        if (input_state.right) data |= IR_FLAG_RIGHT;

        if (data) {
            ir_emitter::emit_car_signal(data);
            last_ir_send = millis();
        }
    }
    if (input_state.left) {
        ir_emitter::emit_left();
    }
    if (input_state.right) {
        ir_emitter::emit_right();
    }
   
    int beforeCode = millis();
    static int last_send = millis();
    if (millis()-last_send > 100){
        last_send = millis();
        ultrasonic::send_distance();
    }
    int afterCode = millis();
    Serial.println(afterCode - beforeCode);
    
    net::wifi::process_wifi_data();

    static int last_send = millis();
    if (millis()-last_send > 100){
        last_send = millis();
        ultrasonic::send_distance();
    }

    static int last_wifi_check = millis();
    //method call is dependent on the wifi_strength variable, which will give an integer usually between -30 to -90 aprox.
    //This is based on the measure that is being taken, the DBM of the signal strength, where the higher it is, the better.
    //For the purpose of this program, a dbm of -60 or higher is deemed as "good", where the signal is stable enough.
    //-60 to -75 is "ok", as it can still be useable but with potential delays.
    //-75 and down is "bad", where delays can be strong and common.
    //This can be experimented with easily by printing the wifi_strength var and trying out the percieved responsiveness
    //and then adjusting the thresholds as desired.
    if (millis() - last_wifi_check > 3000) {
        int wifi_strength = WiFi.RSSI();
        if (wifi_strength > -60 && connection != lcd::connection::good) {
            connection = lcd::connection::good;
            lcd::wifi_strength_colour(connection);
        }

        else if (wifi_strength <= -60 && wifi_strength > -75 && connection != lcd::connection::ok) {
	        connection = lcd::connection::ok;
            lcd::wifi_strength_colour(connection);
        }

        else if (wifi_strength <= -75 && connection != lcd::connection::bad) {
            connection = lcd::connection::bad;
            lcd::wifi_strength_colour(connection);
        }
        last_wifi_check = millis();
    };

    lcd::reset_drawing_offsets();
    yield();
}

