#pragma once
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "robot_game_navigation/terminal_guard.hpp"
#include <termios.h>
#include <unistd.h>
#include <iostream>

class InterfacePlayer : public rclcpp::Node
{
public:
    InterfacePlayer();

private:
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_player_command_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr state_subscriber_;
    void state_callback(const std_msgs::msg::String::SharedPtr msg);
    char get_key();
    TerminalGuard terminal_guard_;
};