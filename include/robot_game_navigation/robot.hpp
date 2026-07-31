#pragma once

#include "robot_game_navigation/base_object.hpp"
#include "robot_game_navigation/position.hpp"
#include "robot_navigation_game_interfaces/msg/position.hpp"

class Robot : public BaseObject
{
public:
    Robot(const std::string &node_name, int id, Position start_pos, Size size, std::string sdf_file);
    void reset() override;
    void state_callback(const std_msgs::msg::String::SharedPtr msg) override;

protected:
    rclcpp::Publisher<robot_navigation_game_interfaces::msg::Position>::SharedPtr publisher_position_;
    rclcpp::TimerBase::SharedPtr pub_position_timer_;
    rclcpp::TimerBase::SharedPtr update_position_timer_;
    std::string action_;
    static const int speed_;
    static const std::unordered_map<std::string, int> command_map_;
    void move_forward();
    void move_backward();
    void rotate_clockwise();
    void rotate_counter_clockwise();
    void idle();
    void update_position();
};