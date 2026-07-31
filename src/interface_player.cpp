#include "robot_game_navigation/interface_player.hpp"

InterfacePlayer::InterfacePlayer() : Node("player_command_publisher")
{
    publisher_player_command_ = this->create_publisher<std_msgs::msg::String>("player_command_topic", 10);

    state_subscriber_ = this->create_subscription<std_msgs::msg::String>(
        "state_topic", 10,
        std::bind(&InterfacePlayer::state_callback, this, std::placeholders::_1));
    RCLCPP_INFO(this->get_logger(), "KeyboardPublisher iniciado. Use as setas do teclado (W S A D).");
    std::thread keyboard_thread([this]()
                                {
        while (rclcpp::ok()) {
            char c = get_key();
            std_msgs::msg::String msg;

            if (c == '\033')
            {
                get_key();
                switch (get_key())
                {
                case 'A': msg.data = "FORWARD"; break;
                case 'B': msg.data = "BACKWARD"; break;
                case 'C': msg.data = "CLOCKWISE"; break;
                case 'D': msg.data = "COUNTER_CLOCKWISE"; break;
                default: continue;
                }
            }

            publisher_player_command_->publish(msg);
            RCLCPP_INFO(this->get_logger(), "Publicou comando: '%s'", msg.data.c_str());
        } });

    keyboard_thread.detach();
}

char InterfacePlayer::get_key()
{
    termios oldt, newt;
    char c;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // modo sem buffer e sem eco
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    c = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return c;
}

void InterfacePlayer::state_callback(const std_msgs::msg::String::SharedPtr msg)
{
    auto msg_str = msg->data;
    RCLCPP_INFO(this->get_logger(), "Received message: '%s'", msg_str.c_str());

    if (msg_str == "FINISHED")
    {
        std_msgs::msg::String msg;
        msg.data = "IDLE";
        publisher_player_command_->publish(msg);
    }
}
