#pragma once

#include <thread>
#include <atomic>

class Clock
{
public:
    Clock(int start_time_in_seconds);
    void start();
    void stop();
    int get_score();

private:
    int start_time_in_seconds_;
    int curr_time_in_seconds_;
    std::atomic<bool> is_running_{false};
    std::thread worker_;
    void score_loop();
};