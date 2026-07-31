#pragma once
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class EnemyController : public rclcpp::Node
{
public:
    EnemyController();

private:
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_enemy_command_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr state_subscriber_;
    void state_callback(const std_msgs::msg::String::SharedPtr msg);
};