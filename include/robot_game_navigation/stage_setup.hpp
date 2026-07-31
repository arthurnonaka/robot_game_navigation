#pragma once

#include <string>
#include <vector>
#include "robot_game_navigation/position.hpp"

struct StageSetup
{
    int id;
    int start_time_in_seconds;
    std::string map_sdf_file;
    Position player_start_position;
    int enemies_number;
    std::vector<Position> enemies_start_position;
    int static_obstacles_number;
    std::vector<Position> static_obstacles_start_position;
    Position player_goal;
};