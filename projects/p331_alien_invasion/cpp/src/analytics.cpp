#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

int meanDistance(const std::vector<Alien> &aliens) {
    if (aliens.empty()) {
        return 0;
    }
    int total = 0;
    for (std::size_t index = 0; index < aliens.size(); ++index) {
        total += aliens[index].distance;
    }
    return total / static_cast<int>(aliens.size());
}

int medianDistance(const std::vector<Alien> &aliens) {
    if (aliens.empty()) {
        return 0;
    }
    std::vector<int> values;
    for (std::size_t index = 0; index < aliens.size(); ++index) {
        values.push_back(aliens[index].distance);
    }
    std::sort(values.begin(), values.end());
    std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

std::string buildStats(const Game &game) {
    int count = static_cast<int>(activeCount(game));
    int mean = meanDistance(game.aliens);
    int median = medianDistance(game.aliens);
    return "STATS active=" + std::to_string(count) +
           " kills=" + std::to_string(game.kills) +
           " breaches=" + std::to_string(game.breaches) +
           " base=" + std::to_string(game.base) +
           " energy=" + std::to_string(game.energy) +
           " ammo=" + std::to_string(game.ammo) +
           " score=" + std::to_string(game.score) +
           " mean=" + std::to_string(mean) +
           " median=" + std::to_string(median);
}
