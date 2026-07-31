#include "robot_game_navigation/score_dao.hpp"
#include <fstream>
#include <iostream>

ScoreDAO::ScoreDAO()
{
    load_scores();
}

void ScoreDAO::load_scores()
{
    std::lock_guard<std::mutex> lock(mutex_);
    scores_.clear();

    try
    {
        YAML::Node root = YAML::LoadFile(FILE_PATH);
        for (const auto &entry : root)
        {
            std::string map_name = entry.first.as<std::string>();
            int score = entry.second.as<int>();
            scores_[map_name] = score;
        }
        std::cout << "[ScoreDAO] Scores loaded from " << FILE_PATH << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << "[ScoreDAO] Could not load scores: " << e.what() << std::endl;
    }
}

void ScoreDAO::save_scores() const
{
    // Aqui pegamos uma cópia local do mapa para liberar o lock rápido
    std::unordered_map<std::string, int> local_scores;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        local_scores = scores_;
    }

    YAML::Emitter out;
    out << YAML::BeginMap;
    for (const auto &pair : local_scores)
    {
        out << YAML::Key << pair.first << YAML::Value << pair.second;
    }
    out << YAML::EndMap;

    std::ofstream fout(FILE_PATH);
    fout << out.c_str();
    fout.close();

    std::cout << "[ScoreDAO] Scores saved to " << FILE_PATH << std::endl;
}

int ScoreDAO::get_high_score(const std::string &map_name)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = scores_.find(map_name);
    return (it != scores_.end()) ? it->second : 0;
}

void ScoreDAO::update_score(const std::string &map_name, int new_score)
{
    bool updated = false;

    {
        std::lock_guard<std::mutex> lock(mutex_);
        int current = scores_.count(map_name) ? scores_[map_name] : 0;

        if (new_score > current)
        {
            scores_[map_name] = new_score;
            updated = true;
        }
    }

    if (updated)
    {
        std::cout << "[ScoreDAO] New high score for map '" << map_name
                  << "': " << new_score << std::endl;
        save_scores(); // fora do lock -> sem risco de deadlock
    }
}