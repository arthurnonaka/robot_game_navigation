#pragma once

#include "robot_game_navigation/robot.hpp"

class PlayerRobot : public Robot
{
public:
    PlayerRobot(const std::string &node_name, int id, Position start_pos, Size size, std::string sdf_file);

protected:
    void player_command_callback(const std_msgs::msg::String::SharedPtr msg);

    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr player_command_subscriber_;
};