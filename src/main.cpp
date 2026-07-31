#include "robot_game_navigation/player_robot.hpp"
#include "robot_game_navigation/interface_player.hpp"
#include "robot_game_navigation/game_controller.hpp"
#include "robot_game_navigation/stage_setup.hpp"
#include "robot_game_navigation/enemy_controller.hpp"
#include "robot_game_navigation/gazebo_launcher.hpp"
#include "rclcpp/rclcpp.hpp"

StageSetup loadStageSetup(const std::string &yaml_path, int stage_number);

int main(int argc, char **argv)
{
    // Game configuration setup
    std::string yaml_path = "/home/nonaka/projects/ros2_ws/src/robot_game_navigation/config/game_config.yaml";

    std::cout << "Selecione o estágio para jogar:" << std::endl;
    std::cout << "1 - Estágio 1" << std::endl;
    std::cout << "2 - Estágio 2" << std::endl;
    std::cout << "3 - Estágio 3" << std::endl;
    std::cout << "Digite o número do estágio: ";

    int choice;
    std::cin >> choice;
    StageSetup setup;

    try
    {
        setup = loadStageSetup(yaml_path, choice);

        std::cout << "\n=== Estágio " << choice << " carregado com sucesso ===" << std::endl;
        std::cout << "Mapa: " << setup.map_sdf_file << std::endl;
        std::cout << "Tempo inicial: " << setup.start_time_in_seconds << "s" << std::endl;
        std::cout << "Posição inicial do jogador: ("
                  << setup.player_start_position.x << ", "
                  << setup.player_start_position.y << ", "
                  << setup.player_start_position.angle << ")" << std::endl;
        std::cout << "Número de inimigos: " << setup.enemies_number << std::endl;
        std::cout << "Número de obstáculos: " << setup.static_obstacles_number << std::endl;
        std::cout << "Objetivo do jogador: ("
                  << setup.player_goal.x << ", "
                  << setup.player_goal.y << ")" << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Erro ao carregar configuração: " << e.what() << std::endl;
        return 1;
    }

    GazeboLauncher::start(setup.map_sdf_file);

    rclcpp::init(argc, argv);

    Position start_pos{0.0, 0.0, 1.57};
    Size size{1.0, 1.0, 1.0};
    auto player_robot_node = std::make_shared<PlayerRobot>("player_node", 1, start_pos, size, "example.sdf");
    auto interface_player_node = std::make_shared<InterfacePlayer>();
    auto enemy_controller_node = std::make_shared<EnemyController>();
    auto game_controller_node = std::make_shared<GameController>(setup);

    rclcpp::executors::MultiThreadedExecutor executor;
    executor.add_node(interface_player_node);
    executor.add_node(player_robot_node);
    executor.add_node(enemy_controller_node);
    executor.add_node(game_controller_node);
    executor.spin();
    rclcpp::shutdown();
    return 0;
}