#include "robot_game_navigation/stage_setup.hpp"
#include <yaml-cpp/yaml.h>
#include <iostream>

StageSetup loadStageSetup(const std::string &yaml_path, int stage_number)
{
    YAML::Node config = YAML::LoadFile(yaml_path);
    auto stages = config["GameSetup"]["StageSetups"];

    if (stage_number < 1 || stage_number > static_cast<int>(stages.size()))
    {
        throw std::runtime_error("Número de estágio inválido!");
    }

    YAML::Node stage = stages[stage_number - 1];
    StageSetup setup;

    setup.id = stage["id"].as<int>();
    setup.start_time_in_seconds = stage["start_time_in_seconds"].as<int>();
    setup.map_sdf_file = stage["map_sdf_file"].as<std::string>();

    auto player = stage["player_start_position"];
    setup.player_start_position = {player["x"].as<float>(), player["y"].as<float>(), player["angle"].as<float>()};

    setup.enemies_number = stage["enemies_number"].as<int>();
    for (const auto &enemy : stage["enemies_start_position"])
    {
        setup.enemies_start_position.push_back(
            {enemy["x"].as<float>(), enemy["y"].as<float>(), enemy["angle"].as<float>()});
    }

    setup.static_obstacles_number = stage["static_obstacles_number"].as<int>();
    for (const auto &obstacle : stage["static_obstacles_start_position"])
    {
        setup.static_obstacles_start_position.push_back(
            {obstacle["x"].as<float>(), obstacle["y"].as<float>(), obstacle["angle"].as<float>()});
    }

    auto goal = stage["player_goal"];
    setup.player_goal = {goal["x"].as<float>(), goal["y"].as<float>(), goal["angle"].as<float>()};

    return setup;
}