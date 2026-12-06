#include "app.hpp"

#include <map>

int median_value(std::vector<int> scores) {
    if (scores.empty()) {
        return 0;
    }
    std::sort(scores.begin(), scores.end());
    std::size_t middle = scores.size() / 2;
    if (scores.size() % 2 == 1) {
        return scores[middle];
    }
    return (scores[middle - 1] + scores[middle]) / 2;
}

std::string common_habitat(const Engine &engine) {
    std::map<std::string, int> counts;
    for (const Animal &animal : engine.animals) {
        counts[animal.habitat] += 1;
    }
    if (counts.empty()) {
        return "none";
    }
    std::string winner;
    int best = -1;
    for (const auto &entry : counts) {
        if (entry.second > best) {
            best = entry.second;
            winner = entry.first;
        }
    }
    return winner;
}

std::string cmd_stats(const Engine &engine) {
    int count = animal_count(engine);
    int score = total_score(engine);
    std::vector<int> scores;
    int rare = 0;
    for (const Animal &animal : engine.animals) {
        scores.push_back(animal.score);
        if (animal.rarity >= 4) {
            rare += 1;
        }
    }
    int mean = count > 0 ? score / count : 0;
    int median = median_value(scores);
    int top = best_score(engine);
    int tracked = tracked_count(engine);
    return "STATS animals=" + std::to_string(count) + " tracked=" + std::to_string(tracked) +
        " untracked=" + std::to_string(count - tracked) + " total_score=" + std::to_string(score) +
        " mean=" + std::to_string(mean) + " median=" + std::to_string(median) + " top=" + std::to_string(top) +
        " rare=" + std::to_string(rare) + " common=" + common_habitat(engine);
}
