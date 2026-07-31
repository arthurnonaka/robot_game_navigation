#include "robot_game_navigation/enemy_controller.hpp"
#include <random>

int randomZeroToFour()
{
    // Inicializa gerador de números aleatórios com semente baseada no tempo
    static std::random_device rd;
    static std::mt19937 gen(rd());

    // Define distribuição de 0 a 4
    std::uniform_int_distribution<> distrib(0, 4);

    return distrib(gen);
}

EnemyController::EnemyController() : Node("enemy_command_publisher")
{
    publisher_enemy_command_ = this->create_publisher<std_msgs::msg::String>("/enemy/enemy_command_topic", 10);

    state_subscriber_ = this->create_subscription<std_msgs::msg::String>(
        "state_topic", 10,
        std::bind(&EnemyController::state_callback, this, std::placeholders::_1));
    RCLCPP_INFO(this->get_logger(), "KeyboardPublisher iniciado. Use as setas do teclado (W S A D).");
    std::thread command_thread([this]()
                               {
        while (rclcpp::ok()) {
            std_msgs::msg::String msg;

            switch (randomZeroToFour())
            {
            case 0: msg.data = "FORWARD"; break;
            case 1: msg.data = "BACKWARD"; break;
            case 2: msg.data = "CLOCKWISE"; break;
            case 3: msg.data = "COUNTER_CLOCKWISE"; break;
            case 4: msg.data = "IDLE"; break;
            default: continue;
            }

            publisher_enemy_command_->publish(msg);
            RCLCPP_INFO(this->get_logger(), "Publicou comando: '%s'", msg.data.c_str());
            std::this_thread::sleep_for(std::chrono::seconds(1));
        } });

    command_thread.detach();
}

void EnemyController::state_callback(const std_msgs::msg::String::SharedPtr msg)
{
    auto msg_str = msg->data;
    RCLCPP_INFO(this->get_logger(), "Received message: '%s'", msg_str.c_str());

    if (msg_str == "FINISHED")
    {
        std_msgs::msg::String msg;
        msg.data = "IDLE";
        publisher_enemy_command_->publish(msg);
    }
}
