#include "robot_game_navigation/obstacle.hpp"

Obstacle::Obstacle(const std::string &node_name, int id, Position start_pos, Size size, std::string sdf_file)
    : BaseObject(node_name, id, start_pos, size, sdf_file) {}