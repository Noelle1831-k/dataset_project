#include "app.hpp"

#include <algorithm>

long long medianOf(std::vector<long long> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t count = values.size();
    std::size_t mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

std::string summarize(const World &world) {
    long long alive = 0;
    long long totalHp = 0;
    for (std::size_t index = 0; index < world.fighters.size(); index += 1) {
        const Fighter &fighter = world.fighters[index];
        if (fighter.alive) {
            alive += 1;
        }
        totalHp += fighter.hp;
    }
    long long total = static_cast<long long>(world.fighters.size());
    long long dead = total - alive;
    long long mean = total > 0 ? totalHp / total : 0;
    std::vector<long long> heights;
    for (std::size_t index = 0; index < world.fighters.size(); index += 1) {
        heights.push_back(world.fighters[index].hp);
    }
    long long middle = medianOf(heights);
    long long topScore = bestScore(world);
    return "OK STATS " + std::to_string(alive) + " " + std::to_string(dead) + " " +
           std::to_string(totalHp) + " " + std::to_string(mean) + " " +
           std::to_string(middle) + " " + std::to_string(topScore) + " " +
           std::to_string(world.points) + " " + std::to_string(world.unlocked.size());
}
