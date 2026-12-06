#include "app.hpp"

using namespace std;

Snapshot make_snapshot(const Game &game) {
    Snapshot saved;
    saved.level = game.level;
    saved.row = game.row;
    saved.col = game.col;
    saved.ticks = game.ticks;
    saved.moves = game.moves;
    saved.completed = game.completed;
    saved.active = game.active;
    saved.runs = game.runs.size();
    return saved;
}

void restore_snapshot(Game &game, const Snapshot &saved) {
    game.level = saved.level;
    game.row = saved.row;
    game.col = saved.col;
    game.ticks = saved.ticks;
    game.moves = saved.moves;
    game.completed = saved.completed;
    game.active = saved.active;
    if (game.runs.size() > saved.runs) {
        game.runs.resize(saved.runs);
    }
}

void history_push(Game &game) {
    if (static_cast<int>(game.history.size()) >= HISTORY_CAPACITY) {
        game.history.erase(game.history.begin());
    }
    game.history.push_back(make_snapshot(game));
}

int history_depth(const Game &game) {
    return static_cast<int>(game.history.size());
}

bool history_undo(Game &game) {
    if (game.history.empty()) {
        return false;
    }
    Snapshot saved = game.history.back();
    game.history.pop_back();
    restore_snapshot(game, saved);
    return true;
}

void history_clear(Game &game) {
    if (game.history.empty()) {
        return;
    }
    game.history.clear();
}
