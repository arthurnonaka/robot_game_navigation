#pragma once

#include "robot_game_navigation/base_object.hpp"

class Obstacle : public BaseObject
{
public:
    Obstacle(const std::string &node_name, int id, Position start_pos, Size size, std::string sdf_file);
};