#include "app.hpp"

#include <algorithm>

namespace analytics {

int trunc_div(int numerator, int denominator) {
    if (denominator == 0) {
        return 0;
    }
    int magnitude = std::abs(numerator) / denominator;
    if (numerator < 0) {
        return -magnitude;
    }
    return magnitude;
}

int lower_median(std::vector<int> values) {
    std::sort(values.begin(), values.end());
    if (values.empty()) {
        return 0;
    }
    size_t middle = (values.size() - 1) / 2;
    return values[middle];
}

std::string stats_line(const State &state) {
    std::vector<int> totals;
    for (size_t index = 0; index < state.players.size(); index += 1) {
        totals.push_back(state.players[index].total);
    }
    int total = store::total_score(state);
    int mean = trunc_div(total, state.turn);
    int median = lower_median(totals);
    int high = totals[0];
    for (size_t index = 1; index < totals.size(); index += 1) {
        if (totals[index] > high) {
            high = totals[index];
        }
    }
    int lead = ranking::leader_index(state);
    std::string leader = state.players[lead].name;
    const char *rule = state.rule_enabled ? "ON" : "OFF";
    int threshold = state.rule_enabled ? state.threshold : 0;
    int bonus = state.rule_enabled ? state.bonus : 0;
    char buffer[512];
    std::snprintf(
        buffer, sizeof(buffer),
        "OK STATS players=%d turns=%d total=%d mean=%d median=%d high=%d "
        "leader=%s rule=%s threshold=%d bonus=%d",
        static_cast<int>(state.players.size()), state.turn, total, mean,
        median, high, leader.c_str(), rule, threshold, bonus);
    return std::string(buffer);
}

}
