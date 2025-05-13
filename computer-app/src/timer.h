#ifndef TIMER_H
#define TIMER_H

#include <chrono>

namespace timer {
    inline std::chrono::time_point<std::chrono::steady_clock> now() {
        return std::chrono::steady_clock::now();        
    }

    // Gets the current time, since epoch, in milliseconds
    inline uint32_t now_ms() {
        auto epoch =  std::chrono::steady_clock::now().time_since_epoch();
        auto milliseconds =  std::chrono::duration_cast<std::chrono::milliseconds>(epoch).count();
        return static_cast<uint32_t>(milliseconds);
    }

    inline long duration_millis(std::chrono::time_point<std::chrono::steady_clock> start,
                                std::chrono::time_point<std::chrono::steady_clock> end) {

        return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    }

}

#endif // TIMER_H
