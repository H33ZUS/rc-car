#ifndef TIMER_H
#define TIMER_H

#include <chrono>

namespace timer {
    inline std::chrono::time_point<std::chrono::steady_clock> now() {
        return std::chrono::steady_clock::now();        
    }

    inline long duration_millis(std::chrono::time_point<std::chrono::steady_clock> start,
                                std::chrono::time_point<std::chrono::steady_clock> end) {

        return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    }
}

#endif // TIMER_H
