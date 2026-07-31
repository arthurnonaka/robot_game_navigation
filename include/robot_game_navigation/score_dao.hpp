#pragma once
#include <string>
#include <unordered_map>
#include <yaml-cpp/yaml.h>
#include <mutex>

class ScoreDAO
{
public:
    explicit ScoreDAO();

    void load_scores();
    void save_scores() const;

    int get_high_score(const std::string &map_name);
    void update_score(const std::string &map_name, int new_score);

private:
    const std::string FILE_PATH = "/home/nonaka/projects/ros2_ws/src/robot_game_navigation/scores.yaml";
    std::unordered_map<std::string, int> scores_;
    mutable std::mutex mutex_;
};