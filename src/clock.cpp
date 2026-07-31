#include "robot_game_navigation/clock.hpp"
#include <thread>
#include <chrono>
#include <atomic>

Clock::Clock(int start_time_in_seconds) : start_time_in_seconds_(start_time_in_seconds), curr_time_in_seconds_(start_time_in_seconds)
{
}

int Clock::get_score()
{
    return curr_time_in_seconds_;
}

void Clock::start()
{
    is_running_ = true;
    worker_ = std::thread(&Clock::score_loop, this);
}

void Clock::stop()
{
    is_running_ = false;
    if (worker_.joinable())
        worker_.join();
}

void Clock::score_loop()
{
    while (is_running_)
    {
        curr_time_in_seconds_ -= 1;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}
