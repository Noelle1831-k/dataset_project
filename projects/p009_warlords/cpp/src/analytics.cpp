#include "app.hpp"
#include <algorithm>

namespace analytics {

Stats collect_stats(World &world, const std::string &owner, bool has_owner) {
    std::vector<int> troops;
    int total_gold = 0;
    for (size_t i = 0; i < world.provinces.size(); i += 1) {
        Province &province = world.provinces[i];
        if (has_owner && province.owner != owner) {
            continue;
        }
        troops.push_back(province.troops);
        total_gold += province.gold;
    }
    Stats stats;
    stats.count = static_cast<int>(troops.size());
    stats.troops = 0;
    stats.gold = total_gold;
    for (size_t i = 0; i < troops.size(); i += 1) {
        stats.troops += troops[i];
    }
    if (stats.count == 0) {
        stats.mean = 0;
        stats.median = 0;
        stats.maximum = 0;
    } else {
        stats.mean = stats.troops / stats.count;
        std::sort(troops.begin(), troops.end());
        if (stats.count % 2 == 1) {
            stats.median = troops[static_cast<size_t>(stats.count / 2)];
        } else {
            int left = troops[static_cast<size_t>(stats.count / 2 - 1)];
            int right = troops[static_cast<size_t>(stats.count / 2)];
            stats.median = (left + right) / 2;
        }
        stats.maximum = troops[static_cast<size_t>(stats.count - 1)];
    }
    return stats;
}

std::string stats_line(World &world, const std::string &owner, bool has_owner) {
    Stats stats = collect_stats(world, owner, has_owner);
    return "STATS count=" + std::to_string(stats.count) +
           " troops=" + std::to_string(stats.troops) +
           " gold=" + std::to_string(stats.gold) +
           " mean=" + std::to_string(stats.mean) +
           " median=" + std::to_string(stats.median) +
           " max=" + std::to_string(stats.maximum);
}

int power_total(World &world, const std::string &owner, bool has_owner) {
    int total = 0;
    for (size_t i = 0; i < world.provinces.size(); i += 1) {
        Province &province = world.provinces[i];
        if (has_owner && province.owner != owner) {
            continue;
        }
        total += province.troops * 10 + store::score_bonus(province.terrain);
    }
    return total;
}

}
