#include "network/custom-protocol.h"
#include "networking.h"
#include "timer.h"
#include "heartbeat.h"
#include <print>


namespace heartbeat_header {

    constexpr unsigned long TIMEOUT_MS = 2000;
    static auto last_response = timer::now();

    bool is_connection_alive(){
        if (timer::duration_millis(last_response, timer::now()) > TIMEOUT_MS) {
            std::println("Connection to Wio terminal lost");
            return true;
        } 
    }

    void update_last_response(){
        last_response = timer::now();
    }
}