#include "app.hpp"

namespace store {

int find_player(const State &state, const std::string &name) {
    for (size_t index = 0; index < state.players.size(); index += 1) {
        if (state.players[index].name == name) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

int total_score(const State &state) {
    int total = 0;
    for (size_t index = 0; index < state.players.size(); index += 1) {
        total += state.players[index].total;
    }
    return total;
}

void reset_state(State &state, const std::string &game,
                 const std::vector<std::string> &names) {
    state.game = game;
    state.players.clear();
    for (size_t index = 0; index < names.size(); index += 1) {
        Player player;
        player.name = names[index];
        state.players.push_back(player);
    }
    state.initialized = true;
    state.rule_enabled = false;
    state.threshold = 0;
    state.bonus = 0;
    state.turn = 0;
    state.history.clear();
}

}
