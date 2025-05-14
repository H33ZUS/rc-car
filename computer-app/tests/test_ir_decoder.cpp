#include <iostream>
#include <cassert>
#include <thread>
#include <chrono>



std::string decodeIR(int code){
    if (code == 0xFF02FD) return "FORWARD";
    if (code == 0xFF9867) return "REVERSE";
    if (code == 0xFFE01F) return "LEFT";
    if (code == 0xFF0906F) return "RIGHT";
    if (code == 0xFFA857) return "SWITCH MODE";
    return "UNKNOWN";
}

int main(){
    assert(decodeIR(0xFF02FD) == "FORWARD");
    assert(decodeIR(0xFF9867) == "REVERSE");
    assert(decodeIR(0xFFE01F) == "LEFT");
    assert(decodeIR(0xFF0906F) == "RIGHT");
    assert(decodeIR(0xFFA857) == "SWITCH MODE");
    assert(decodeIR(0x123456) == "UNKNOWN"); // test unknown code

    std::cout << "All tests passed" << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(2)); // check if test actually runs
    return 0;
}