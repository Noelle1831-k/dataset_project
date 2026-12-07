#include "app.hpp"

namespace query {

std::string query_player(const State &state, const std::string &name) {
    int index = store::find_player(state, name);
    if (index < 0) {
        return "";
    }
    const Player &player = state.players[index];
    int rank = ranking::rank_of(state, index);
    char buffer[256];
    std::snprintf(buffer, sizeof(buffer),
                  "OK QUERY %s total=%d plays=%d best=%d last=%d rank=%d",
                  player.name.c_str(), player.total, player.plays,
                  player.best, player.last, rank);
    return std::string(buffer);
}

std::vector<std::string> leaderboard_lines(const State &state, int limit) {
    std::vector<int> order = ranking::top_indices(state, limit);
    std::vector<std::string> lines;
    lines.push_back("OK RANK " + std::to_string(order.size()));
    for (size_t position = 0; position < order.size(); position += 1) {
        const Player &player = state.players[order[position]];
        char buffer[128];
        std::snprintf(buffer, sizeof(buffer), "%d %s %d %d",
                      static_cast<int>(position) + 1, player.name.c_str(),
                      player.total, player.plays);
        lines.push_back(std::string(buffer));
    }
    return lines;
}

}
