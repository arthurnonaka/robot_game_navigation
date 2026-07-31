#pragma once

#include "robot_game_navigation/position.hpp"
#include "robot_game_navigation/size.hpp"
#include <iostream>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class BaseObject : public rclcpp::Node
{
public:
    BaseObject(const std::string &node_name,
               int id,
               Position start_pos,
               Size size,
               std::string sdf_file);

    virtual void reset();
    virtual void state_callback(const std_msgs::msg::String::SharedPtr msg);

protected:
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr state_subscriber_;
    int id_;
    Position start_position_;
    Position curr_position_;
    Size size_;
    std::string sdf_file_;
};
