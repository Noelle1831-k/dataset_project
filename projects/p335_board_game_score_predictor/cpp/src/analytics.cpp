#include "app.hpp"

#include <algorithm>
#include <cstdlib>

std::vector<int> skill_values(const Store &store) {
    std::vector<int> values;
    for (size_t index = 0; index < store.players.size(); ++index) {
        values.push_back(store.players[index].skill);
    }
    std::sort(values.begin(), values.end());
    return values;
}

int average_skill(const Store &store) {
    int count = player_count(store);
    if (count == 0) {
        return 0;
    }
    int total = 0;
    for (size_t index = 0; index < store.players.size(); ++index) {
        total += store.players[index].skill;
    }
    return total / count;
}

int median_skill(const Store &store) {
    std::vector<int> values = skill_values(store);
    int count = static_cast<int>(values.size());
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[static_cast<size_t>(middle)];
    }
    int left = values[static_cast<size_t>(middle - 1)];
    int right = values[static_cast<size_t>(middle)];
    return (left + right) / 2;
}

int average_actual(const Store &store) {
    int games = total_games(store);
    if (games == 0) {
        return 0;
    }
    return total_actual(store) / games;
}

int outlier_player(const Store &store) {
    int best_pid = 0;
    int best_gap = -1;
    for (size_t index = 0; index < store.players.size(); ++index) {
        const Player &player = store.players[index];
        int gap = std::abs(bias_of(player));
        if (gap > best_gap) {
            best_gap = gap;
            best_pid = player.pid;
        } else if (gap == best_gap && player.pid < best_pid) {
            best_pid = player.pid;
        }
    }
    return best_pid;
}

int predicted_total(const Store &store, const std::string &gtype) {
    int total = 0;
    int count = player_count(store);
    for (size_t index = 0; index < store.players.size(); ++index) {
        total += predict_score(store.players[index], gtype, count);
    }
    return total;
}

int normalized_average(const Store &store) {
    int count = player_count(store);
    if (count == 0) {
        return 0;
    }
    return trunc_div(predicted_total(store, "ARENA"), count);
}

std::string stats_line(const Store &store) {
    std::string line = "STATS players=" + std::to_string(player_count(store));
    line += " games=" + std::to_string(total_games(store));
    line += " avg_skill=" + std::to_string(average_skill(store));
    line += " median_skill=" + std::to_string(median_skill(store));
    line += " avg_actual=" + std::to_string(average_actual(store));
    line += " best=" + std::to_string(best_player(store, "ARENA"));
    line += " outlier=" + std::to_string(outlier_player(store));
    return line;
}
