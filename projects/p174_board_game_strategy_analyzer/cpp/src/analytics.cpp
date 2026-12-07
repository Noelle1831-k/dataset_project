#include "app.hpp"

std::string format_eval(const Strategy &strat) {
    return "OK EVAL " + std::to_string(strat.sid) + " " + std::to_string(score_of(strat)) + " " +
           std::to_string(winrate_bp(strat));
}

std::string format_state(const Strategy &strat) {
    return "STATE " + std::to_string(strat.sid) + " " + strat.name + " " + std::to_string(strat.lane) +
           " " + std::to_string(strat.power) + " " + std::to_string(strat.games) + " " +
           std::to_string(strat.wins) + " " + std::to_string(strat.turns) + " " +
           std::to_string(score_of(strat));
}

std::string format_stats(const Store &store) {
    std::vector<Strategy> items = store.ordered();
    int total = static_cast<int>(items.size());
    long games = 0;
    long wins = 0;
    std::vector<int> powers;
    for (size_t i = 0; i < items.size(); i += 1) {
        games += items[i].games;
        wins += items[i].wins;
        powers.push_back(items[i].power);
    }
    int rate = 0;
    if (games > 0) {
        rate = static_cast<int>((wins * 10000) / games);
    }
    int mean = 0;
    if (total > 0) {
        mean = static_cast<int>(store.total_power() / total);
    }
    int median = median_power(powers);
    int high = 0;
    int low = 0;
    spread(powers, high, low);
    return "STATS " + std::to_string(total) + " " + std::to_string(games) + " " + std::to_string(wins) +
           " " + std::to_string(rate) + " " + std::to_string(mean) + " " + std::to_string(median) +
           " " + std::to_string(high) + " " + std::to_string(low);
}
