#include "robot_game_navigation/game_controller.hpp"
#include "robot_game_navigation/position.hpp"
#include "robot_game_navigation/score_dao.hpp"

#include <cmath>

using namespace std::chrono_literals;

GameController::GameController(StageSetup stage_setup) : Node("game_controller_node")
{
    stage_setup_ = stage_setup;
    position_subscriber_ = this->create_subscription<robot_navigation_game_interfaces::msg::Position>(
        "position_topic", 10,
        std::bind(&GameController::check_goal, this, std::placeholders::_1));
    publisher_state_ = this->create_publisher<std_msgs::msg::String>("state_topic", 10);
    clock_ = std::make_unique<Clock>(stage_setup.start_time_in_seconds);

    start_timer_ = this->create_wall_timer(
        std::chrono::milliseconds(100),
        [this]()
        {
            this->start();
            start_timer_->cancel(); // executa só uma vez
        });
}

void GameController::start()
{
    curr_state_ = "RUNNING";
    publish_message(curr_state_);
    is_running_ = true;
    clock_->start();
    RCLCPP_INFO(this->get_logger(), "Starting game");
}

void GameController::publish_message(const std::string &msg)
{
    if (!publisher_state_)
    {
        RCLCPP_WARN(this->get_logger(), "Publisher not initialized, cannot publish message");
        return;
    }

    std_msgs::msg::String msg_to_send;
    msg_to_send.data = msg;

    publisher_state_->publish(msg_to_send);

    RCLCPP_INFO(this->get_logger(), "Published message: '%s'", msg.c_str());
}

bool GameController::is_running()
{
    return is_running_;
}

void GameController::check_goal(const robot_navigation_game_interfaces::msg::Position::SharedPtr msg)
{
    if (clock_->get_score() <= 0)
    {
        curr_state_ = "FINISHED";
        clock_->stop();
        int score = clock_->get_score();
        RCLCPP_INFO(this->get_logger(), "Time out! Score: '%d'", score);
        publish_message(curr_state_);
        // rclcpp::shutdown();
    }

    Position goal = stage_setup_.player_goal;

    auto curr_x = msg->x;
    auto curr_y = msg->y;

    const float distance = calculate_distance(goal.x, goal.y, curr_x, curr_y);
    if (distance < 1.0f && curr_state_ != "FINISHED")
    {
        curr_state_ = "FINISHED";
        clock_->stop();
        int score = clock_->get_score();
        ScoreDAO dao;
        dao.update_score("map" + std::to_string(stage_setup_.id), score);
        RCLCPP_INFO(this->get_logger(), "Goal achieved! Score: '%d'", score);
        publish_message(curr_state_);
        // rclcpp::shutdown();
    }
}

float GameController::calculate_distance(float x1, float y1, float x2, float y2)
{
    return std::sqrt(std::pow(x2 - x1, 2) + std::pow(y2 - y1, 2));
}
