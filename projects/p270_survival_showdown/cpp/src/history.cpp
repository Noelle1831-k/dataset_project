#include "app.hpp"

using namespace std;

static const size_t DEPTH = 64;

void history_clear(History &history) {
    history.stack.clear();
}

void history_record(History &history, const GameState &state) {
    history.stack.push_back(clone_state(state));
    while (history.stack.size() > DEPTH) {
        history.stack.erase(history.stack.begin());
    }
}

void history_drop_last(History &history) {
    if (!history.stack.empty()) {
        history.stack.pop_back();
    }
}

int history_depth(const History &history) {
    return static_cast<int>(history.stack.size());
}

GameState history_undo(History &history) {
    if (history.stack.empty()) {
        throw CmdError("NO_UNDO");
    }
    GameState snapshot = history.stack.back();
    history.stack.pop_back();
    return snapshot;
}

string undo_line(const GameState &state) {
    return "UNDO ok tick=" + to_string(state.tick) + " enemies=" + to_string(enemy_count(state)) +
           " hp=" + to_string(state.hp);
}
