#pragma once

#include "robot_game_navigation/robot.hpp"

class EnemyRobot : public Robot
{
public:
    EnemyRobot(const std::string &node_name, int id, Position start_pos, Size size, std::string sdf_file);

protected:
    void enemy_command_callback(const std_msgs::msg::String::SharedPtr msg);

    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr enemy_command_subscriber_;
};