#include "app.hpp"

long long median_remaining(const GameState &state) {
    std::vector<long long> values;
    for (size_t index = 0; index < state.players.size(); index += 1) {
        values.push_back(state.players[index].remaining);
    }
    std::sort(values.begin(), values.end());
    size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

std::string format_stats(const GameState &state) {
    long long total_remaining = 0;
    long long total_used = 0;
    long long low_count = 0;
    long long maximum = 0;
    long long minimum = 0;
    for (int index = 0; index < state.count; index += 1) {
        const Player &player = state.players[static_cast<size_t>(index)];
        total_remaining += player.remaining;
        total_used += player.used;
        if (player.remaining <= state.alert_ms) {
            low_count += 1;
        }
        if (index == 0 || player.remaining > maximum) {
            maximum = player.remaining;
        }
        if (index == 0 || player.remaining < minimum) {
            minimum = player.remaining;
        }
    }
    long long mean_remaining = total_remaining / state.count;
    int leader = best_player(state);
    return "STATS " + std::to_string(total_remaining) + " " + std::to_string(total_used) + " " +
           std::to_string(mean_remaining) + " " + std::to_string(median_remaining(state)) + " " +
           std::to_string(maximum) + " " + std::to_string(minimum) + " " +
           std::to_string(low_count) + " " + std::to_string(leader);
}
