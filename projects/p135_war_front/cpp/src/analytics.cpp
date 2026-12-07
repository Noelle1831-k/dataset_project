#include "app.hpp"
#include <algorithm>

int median_enemy(const World &world) {
    std::vector<int> values;
    for (const Sector &sec : world.sectors) {
        values.push_back(sec.enemy);
    }
    std::sort(values.begin(), values.end());
    std::size_t mid = values.size() / 2;
    return values[mid];
}

int max_own(const World &world) {
    int best = 0;
    for (const Sector &sec : world.sectors) {
        if (sec.own > best) {
            best = sec.own;
        }
    }
    return best;
}

int min_enemy(const World &world) {
    bool seen = false;
    int best = 0;
    for (const Sector &sec : world.sectors) {
        if (!seen || sec.enemy < best) {
            best = sec.enemy;
            seen = true;
        }
    }
    return best;
}

int battle_score(const World &world) {
    int score = controlled_count(world) * 100 + total_own(world) * 2 + world.reserve;
    return score - total_enemy(world);
}

std::vector<std::string> stats_lines(const World &world) {
    int own = total_own(world);
    int enemy = total_enemy(world);
    int controlled = controlled_count(world);
    int avgEnemy = enemy / SECTOR_COUNT;
    std::vector<std::string> lines;
    lines.push_back("STATS " + std::to_string(own) + " " + std::to_string(enemy) + " "
        + std::to_string(controlled) + " " + std::to_string(world.reserve) + " "
        + std::to_string(avgEnemy) + " " + std::to_string(median_enemy(world)) + " "
        + std::to_string(battle_score(world)));
    lines.push_back("STATS2 " + std::to_string(max_own(world)) + " "
        + std::to_string(min_enemy(world)) + " " + std::to_string(controlled * 2000));
    return lines;
}
