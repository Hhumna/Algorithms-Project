#ifndef TIMER_H
#define TIMER_H

#include <chrono>

class Timer {
private:
    std::chrono::high_resolution_clock::time_point startTime;
    std::chrono::high_resolution_clock::time_point endTime;
    bool running;
    
public:
    Timer() : running(false) {}
    
    void start() {
        startTime = std::chrono::high_resolution_clock::now();
        running = true;
    }
    
    void stop() {
        endTime = std::chrono::high_resolution_clock::now();
        running = false;
    }
    
    double getElapsedMilliseconds() const {
        auto end = running ? std::chrono::high_resolution_clock::now() : endTime;
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - startTime);
        return duration.count() / 1000.0;
    }
    
    double getElapsedSeconds() const {
        return getElapsedMilliseconds() / 1000.0;
    }
};

#endif // TIMER_H
