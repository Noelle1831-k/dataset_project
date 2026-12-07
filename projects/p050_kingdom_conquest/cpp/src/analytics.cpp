#include "app.hpp"

std::vector<int> free_defenses(const Kingdom &k) {
    std::vector<int> values;
    for (std::size_t index = 0; index < k.targets.size(); index += 1) {
        if (!k.targets[index].conquered) {
            values.push_back(k.targets[index].defense);
        }
    }
    return values;
}

int mean_defense(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    int total = 0;
    for (std::size_t index = 0; index < values.size(); index += 1) {
        total += values[index];
    }
    return total / static_cast<int>(values.size());
}

int median_defense(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    int index = (static_cast<int>(values.size()) - 1) / 2;
    return values[static_cast<std::size_t>(index)];
}

std::vector<std::string> analytics_stats(const Kingdom &k) {
    std::vector<int> values = free_defenses(k);
    std::string line = "STATS tick=" + std::to_string(k.tick);
    line += " buildings=" + std::to_string(building_total(k));
    line += " army=" + std::to_string(army_total(k));
    line += " power=" + std::to_string(combat_power(k));
    line += " defense=" + std::to_string(wall_defense(k));
    line += " gold=" + std::to_string(k.gold);
    line += " food=" + std::to_string(k.food);
    line += " wood=" + std::to_string(k.wood);
    line += " conquered=" + std::to_string(conquered_total(k));
    line += " mean_def=" + std::to_string(mean_defense(values));
    line += " median_def=" + std::to_string(median_defense(values));
    return std::vector<std::string>{line};
}
