#include "app.hpp"

static bool compare_rank_rows(const RankRow &left, const RankRow &right) {
    if (left.remaining != right.remaining) {
        return left.remaining > right.remaining;
    }
    if (left.used != right.used) {
        return left.used < right.used;
    }
    return left.index < right.index;
}

std::vector<RankRow> ranked_players(const GameState &state) {
    std::vector<RankRow> rows;
    for (int index = 0; index < state.count; index += 1) {
        RankRow row;
        row.index = index;
        row.remaining = state.players[static_cast<size_t>(index)].remaining;
        row.used = state.players[static_cast<size_t>(index)].used;
        row.turns = state.players[static_cast<size_t>(index)].turns;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), compare_rank_rows);
    return rows;
}

std::string format_rank(const GameState &state) {
    std::vector<RankRow> rows = ranked_players(state);
    std::string output = "RANK " + std::to_string(rows.size());
    for (size_t index = 0; index < rows.size(); index += 1) {
        output += " " + std::to_string(rows[index].index + 1);
        output += " " + std::to_string(rows[index].remaining);
        output += " " + std::to_string(rows[index].used);
    }
    return output;
}

int best_player(const GameState &state) {
    std::vector<RankRow> rows = ranked_players(state);
    if (rows.empty()) {
        return 0;
    }
    return rows[0].index + 1;
}
