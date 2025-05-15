#include "Arduino.h"
#include "rpcWiFi.h"
#include "variant.h"
#include"TFT_eSPI.h"

#include "ir-emitter.h"

#include "networking.h"
#include "input-handler.h"
#include "lcd-screen.h"
#include "ultrasonic-sensor.h"
#include "pins.h"

TFT_eSPI tft;

static bool good_connection, ok_connection, bad_connection;

#define WIFI_SSID ""
#define WIFI_PASSWORD ""

#define UDP_PORT 11000

#define BOOL_TO_STR(x) x ? F("1") : F("0")
// #define DEBUG

void setup() {
    const int serial_baud = 115200;
    Serial.begin(serial_baud);

    // Initialize wifi and set up udp socket
    net::init(WIFI_SSID, WIFI_PASSWORD, UDP_PORT);

    lcd::init_display();
    ir_emitter::init_ir(WIO_IR);

    pinMode(pin::hc_sr04_trig, OUTPUT);
    pinMode(pin::hc_sr04_echo, INPUT);
}

void loop() {
    net::process_incoming_packets();
    Serial.println(good_connection);

    #ifdef DEBUG
    lcd::write_label_screen(F("IP Address:"), net::wifi::get_local_ipv4().toString().c_str());
    #endif // DEBUG
    
    input_handler::InputState input_state = input_handler::get_state();

    #ifdef DEBUG
    lcd::write_label_screen(F("Forward:"), BOOL_TO_STR(input_state.forward));
    lcd::write_label_screen(F("Backward:"), BOOL_TO_STR(input_state.backward));
    lcd::write_label_screen(F("Left:"), BOOL_TO_STR(input_state.left));
    lcd::write_label_screen(F("Right:"), BOOL_TO_STR(input_state.right));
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
    
    net::wifi::process_wifi_data();

    /*static int last_send = millis();
>>>>>>> origin/main
    if (millis()-last_send > 100){
        last_send = millis();
        ultrasonic::send_distance();
    }*/

    static int last_wifi_check = millis();
    if (millis()-last_wifi_check > 3000) {
        int wifi_strength = WiFi.RSSI();
        if (wifi_strength > -60 && good_connection == false) {
            good_connection = true;
            ok_connection = false;
            bad_connection = false;
            lcd::wifi_strength_colour(lcd::connection::good);
        }

        else if (wifi_strength <= -60 && wifi_strength > -75 && ok_connection == false) {
            good_connection = false;
            ok_connection = true;
            bad_connection = false;
            lcd::wifi_strength_colour(lcd::connection::ok);
        }

        else if (wifi_strength <= -75 && bad_connection == false) {
            good_connection = false;
            ok_connection = false;
            bad_connection = true;
            lcd::wifi_strength_colour(lcd::connection::bad);
        }

        last_wifi_check = millis();
        Serial.println(last_wifi_check);
        lcd::wifi_strength_colour(WiFi.RSSI());
    };

    lcd::reset_drawing_offsets();
    yield();
}

