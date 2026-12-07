#include "app.hpp"

void record_snapshot(Game &game, const std::string &action) {
    game.undo_stack.push_back(
        Snapshot(action, clone_piece_map(game.pieces)));
}

int history_size(const Game &game) {
    return static_cast<int>(game.undo_stack.size());
}

std::string last_action(const Game &game) {
    if (game.undo_stack.empty()) {
        return "NONE";
    }
    return game.undo_stack.back().action;
}

std::string undo_count(Game &game, int count) {
    if (count < 1 || count > static_cast<int>(game.undo_stack.size())) {
        return "ERR UNDO_EMPTY";
    }
    for (int step = 0; step < count; ++step) {
        Snapshot snap = game.undo_stack.back();
        game.undo_stack.pop_back();
        game.pieces = clone_piece_map(snap.pieces);
    }
    return "OK UNDO";
}

void clear_history(Game &game) {
    game.undo_stack.clear();
}
