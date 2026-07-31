#include "robot_game_navigation/player_robot.hpp"

PlayerRobot::PlayerRobot(const std::string &node_name, int id, Position start_pos, Size size, std::string sdf_file)
    : Robot(node_name, id, start_pos, size, sdf_file)
{
    player_command_subscriber_ = this->create_subscription<std_msgs::msg::String>(
        "player_command_topic", 10,
        std::bind(&PlayerRobot::player_command_callback, this, std::placeholders::_1));
}

void PlayerRobot::player_command_callback(const std_msgs::msg::String::SharedPtr msg)
{
    auto msg_str = msg->data.c_str();
    RCLCPP_INFO(this->get_logger(), "Received message: '%s'", msg_str);
    auto it = this->command_map_.find(msg_str);
    if (it != this->command_map_.end())
    {
        int command = it->second;
        switch (command)
        {
        case 1:
            this->move_forward();
            break;

        case 2:
            this->move_backward();
            break;

        case 3:
            this->rotate_clockwise();
            break;

        case 4:
            this->rotate_counter_clockwise();
            break;

        case 0:
            this->idle();
            break;

        default:
            RCLCPP_INFO(this->get_logger(), "Comando não reconhecido, fazendo nada");
            break;
        }
    }
    else
    {
        RCLCPP_WARN(this->get_logger(), "Comando não encontrado no mapa: '%s'", msg_str);
    }
}