#include "app.hpp"

static int median_of(std::vector<int> values) {
    std::sort(values.begin(), values.end());
    int count = static_cast<int>(values.size());
    if (count == 0) {
        return 0;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[static_cast<std::size_t>(mid)];
    }
    int low = values[static_cast<std::size_t>(mid - 1)];
    int high = values[static_cast<std::size_t>(mid)];
    return (low + high) / 2;
}

static void extremes(const std::vector<int> &values, int &high, int &low) {
    if (values.empty()) {
        high = 0;
        low = 0;
        return;
    }
    low = values[0];
    high = values[0];
    for (std::size_t index = 1; index < values.size(); ++index) {
        int value = values[index];
        if (value < low) {
            low = value;
        } else if (value > high) {
            high = value;
        }
    }
}

static int best_cell(const GameState &state) {
    int best = 0;
    for (std::size_t index = 0; index < state.cells.size(); ++index) {
        if (state.cells[index] > best) {
            best = state.cells[index];
        }
    }
    return best;
}

static int total_of(const std::vector<int> &values) {
    int total = 0;
    for (std::size_t index = 0; index < values.size(); ++index) {
        total += values[index];
    }
    return total;
}

static std::string stats_line(const GameState &state) {
    std::vector<int> scores;
    for (std::map<std::string, Player>::const_iterator it = state.players.begin();
         it != state.players.end(); ++it) {
        scores.push_back(it->second.score);
    }
    int count = player_count(state);
    int total = total_of(scores);
    int mean = count > 0 ? total / count : 0;
    int median = median_of(scores);
    int high = 0;
    int low = 0;
    extremes(scores, high, low);
    std::string line = "STATS " + std::to_string(state.n) + " " + std::to_string(count);
    line += " " + std::to_string(state.tick) + " " + std::to_string(total);
    line += " " + std::to_string(mean) + " " + std::to_string(median);
    line += " " + std::to_string(high) + " " + std::to_string(low);
    line += " " + std::to_string(state.consumed) + " " + std::to_string(best_cell(state));
    return line;
}

Lines cmd_stats(GameState &state, const Lines &tokens) {
    Lines out;
    if (tokens.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!is_ready(state)) {
        out.push_back("ERR NOBOARD");
        return out;
    }
    out.push_back(stats_line(state));
    return out;
}
