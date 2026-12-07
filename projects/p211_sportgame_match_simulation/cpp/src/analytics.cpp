#include "app.hpp"

std::vector<int> player_points(MatchState &state) {
    std::vector<int> values;
    for (int index = 0; index < (int)state.players.size(); index += 1) {
        values.push_back(state.players[index].points);
    }
    return values;
}

int mean_of(const std::vector<int> &values) {
    if (values.size() == 0) {
        return 0;
    }
    int total = 0;
    for (int index = 0; index < (int)values.size(); index += 1) {
        total += values[index];
    }
    return total / (int)values.size();
}

int lower_median(std::vector<int> values) {
    if (values.size() == 0) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    return values[(int)(values.size() - 1) / 2];
}

int margin_of(const MatchState &state) {
    int diff = state.home_score - state.away_score;
    if (diff < 0) {
        return -diff;
    }
    return diff;
}

std::string leader_of(const MatchState &state) {
    if (state.home_score > state.away_score) {
        return "HOME";
    }
    if (state.away_score > state.home_score) {
        return "AWAY";
    }
    return "TIE";
}

std::string best_scorer(MatchState &state) {
    std::vector<Player *> ordered = ranked_players(state);
    if (ordered.size() == 0) {
        return "NONE";
    }
    return ordered[0]->name;
}

std::vector<std::string> stats_command(MatchState &state, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!state.ready) {
        lines.push_back("ERR NOINIT");
        return lines;
    }
    if (args.size() != 0) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    int total = state.home_score + state.away_score;
    std::vector<int> values = player_points(state);
    lines.push_back("STATS ticks=" + std::to_string(state.tick) + " home=" +
                    std::to_string(state.home_score) + " away=" +
                    std::to_string(state.away_score) + " margin=" +
                    std::to_string(margin_of(state)) + " leader=" + leader_of(state) +
                    " total=" + std::to_string(total) + " mean=" +
                    std::to_string(mean_of(values)) + " median=" +
                    std::to_string(lower_median(values)) + " best=" + best_scorer(state));
    return lines;
}
