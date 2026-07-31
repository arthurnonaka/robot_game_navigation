#include "robot_game_navigation/gazebo_launcher.hpp"
#include <cstdlib>
#include <iostream>

void GazeboLauncher::start(const std::string &sdf_path)
{
    std::string command =
        "ros2 launch robot_game_navigation gazebo_sim.launch.py world:=" + sdf_path + " &";

    std::cout << "[GazeboLauncher] Iniciando Gazebo com mapa: " << sdf_path << std::endl;

    int result = std::system(command.c_str());

    if (result != 0)
    {
        std::cerr << "[GazeboLauncher] Falha ao iniciar Gazebo via launch." << std::endl;
    }
}
