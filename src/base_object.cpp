#include "robot_game_navigation/base_object.hpp"
#include <iostream>

BaseObject::BaseObject(const std::string &node_name, int id, Position start_pos, Size size, std::string sdf_file)
    : Node(node_name),
      id_(id),
      start_position_(start_pos),
      curr_position_(start_pos),
      size_(size),
      sdf_file_(sdf_file)
{
    state_subscriber_ = this->create_subscription<std_msgs::msg::String>(
        "state_topic", 10,
        std::bind(&BaseObject::state_callback, this, std::placeholders::_1));
}

void BaseObject::reset()
{
    curr_position_ = start_position_;
    RCLCPP_INFO(this->get_logger(), "Position reset to start position (x=%.2f, y=%.2f, angle=%.2f)",
                start_position_.x, start_position_.y, start_position_.angle);
}

void BaseObject::state_callback(const std_msgs::msg::String::SharedPtr msg)
{
    if (msg->data == "RESET")
    {
        reset();
    }

    RCLCPP_INFO(this->get_logger(), "Received message: '%s'", msg->data.c_str());
}