#include "app.hpp"

const Player *player_at(const GameState &state, int player_id) {
    if (player_id < 1 || player_id > state.count) {
        return nullptr;
    }
    return &state.players[static_cast<size_t>(player_id - 1)];
}

static int paused_value(const GameState &state) {
    if (state.paused) {
        return 1;
    }
    return 0;
}

std::string format_status(const GameState &state, const History &history) {
    const Player *player = player_at(state, state.active + 1);
    if (player == nullptr) {
        return "ERR NO_PLAYER";
    }
    return "STATUS " + std::to_string(state.count) + " " + std::to_string(state.active + 1) +
           " " + player->name + " " + std::to_string(player->remaining) + " " +
           std::to_string(paused_value(state)) + " " + std::to_string(state.alerts) + " " +
           std::to_string(history.depth());
}
