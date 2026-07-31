#include "robot_game_navigation/robot.hpp"

#include <chrono>
#include <memory>
#include <cmath>

using namespace std::chrono_literals;

Robot::Robot(const std::string &node_name, int id, Position start_pos, Size size, std::string sdf_file)
    : BaseObject(node_name, id, start_pos, size, sdf_file)
{
    publisher_position_ = this->create_publisher<robot_navigation_game_interfaces::msg::Position>("position_topic", 10);
    action_ = "IDLE";
    auto timer_callback = [this]()
    {
        if (action_ == "FINISHED")
            return;
        auto message = robot_navigation_game_interfaces::msg::Position();
        message.id = id_;
        message.x = curr_position_.x;
        message.y = curr_position_.y;
        message.angle = curr_position_.angle;
        RCLCPP_INFO_STREAM(this->get_logger(), "Robot [" << message.id << "] Publishing: '" << message.x << ", " << message.y << ", " << message.angle << "'");
        publisher_position_->publish(message);
    };
    pub_position_timer_ = this->create_wall_timer(500ms, timer_callback);

    update_position_timer_ = this->create_wall_timer(10ms, std::bind(&Robot::update_position, this));
}

const int Robot::speed_ = 2; // m/s

const std::unordered_map<std::string, int> Robot::command_map_ = {
    {"IDLE", 0},
    {"FORWARD", 1},
    {"BACKWARD", 2},
    {"CLOCKWISE", 3},
    {"COUNTER_CLOCKWISE", 4}};

void Robot::move_forward()
{
    RCLCPP_INFO_STREAM(this->get_logger(), "Command received MoveForward");
    action_ = "FORWARD";
}

void Robot::move_backward()
{
    RCLCPP_INFO_STREAM(this->get_logger(), "Command received MoveBackward");
    action_ = "BACKWARD";
}

void Robot::rotate_clockwise()
{
    RCLCPP_INFO_STREAM(this->get_logger(), "Command received Rotate Clockwise");
    action_ = "CLOCKWISE";
}

void Robot::rotate_counter_clockwise()
{
    RCLCPP_INFO_STREAM(this->get_logger(), "Command received Rotate Counter Clockwise");
    action_ = "COUNTER_CLOCKWISE";
}

void Robot::idle()
{
    action_ = "FINISHED";
}

void Robot::update_position()
{
    float delta = 100.0f / 10000.0f;
    float distance = delta * speed_;
    if (action_ == "FORWARD")
    {
        curr_position_.x += distance * std::cos(curr_position_.angle);
        curr_position_.y += distance * std::sin(curr_position_.angle);
    }
    else if (action_ == "BACKWARD")
    {
        curr_position_.x -= distance * std::cos(curr_position_.angle);
        curr_position_.y -= distance * std::sin(curr_position_.angle);
    }
    else if (action_ == "CLOCKWISE")
    {
        curr_position_.angle -= 1.75f * delta;
    }
    else if (action_ == "COUNTER_CLOCKWISE")
    {
        curr_position_.angle += 1.75f * delta;
    }
    else if (action_ == "IDLE")
    {
    }
}

void Robot::reset()
{
    action_ = "IDLE";
    BaseObject::reset();
}

void Robot::state_callback(const std_msgs::msg::String::SharedPtr msg)
{
    auto msg_str = msg->data;
    RCLCPP_INFO(this->get_logger(), "Received message: '%s'", msg_str.c_str());

    if (msg_str == "FINISHED")
        action_ = "FINISHED";
    else if (msg_str == "RESET")
        reset();
}
