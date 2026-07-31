#pragma once

#include "rclcpp/rclcpp.hpp"
#include "robot_navigation_game_interfaces/msg/position.hpp"
#include "robot_game_navigation/clock.hpp"
#include "robot_game_navigation/stage_setup.hpp"
#include "std_msgs/msg/string.hpp"
#include "std_msgs/msg/int32.hpp"

class GameController : public rclcpp::Node
{
public:
    GameController(StageSetup stage_setup_);
    void start();
    bool is_running();

private:
    std::unique_ptr<Clock> clock_;
    rclcpp::Subscription<robot_navigation_game_interfaces::msg::Position>::SharedPtr position_subscriber_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_state_;
    rclcpp::TimerBase::SharedPtr start_timer_;
    std::string curr_state_;
    StageSetup stage_setup_;
    void check_goal(const robot_navigation_game_interfaces::msg::Position::SharedPtr msg);
    bool is_running_;
    float calculate_distance(float x1, float y1, float x2, float y2);
    void publish_message(const std::string &msg);
};