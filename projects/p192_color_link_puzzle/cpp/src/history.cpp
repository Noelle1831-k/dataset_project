#include "app.hpp"

const size_t MAX_HISTORY = 512;

size_t history_pending(const Game &game) {
    return game.history.size();
}

void history_record(Game &game) {
    while (history_pending(game) >= MAX_HISTORY) {
        game.history.erase(game.history.begin());
    }
    game.history.push_back(make_snapshot(game));
}

string history_undo(Game &game, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return fail_code("ARGS");
    }
    if (!game.initialized) {
        return fail_code("NOSTATE");
    }
    if (history_pending(game) == 0) {
        return fail_code("UNDO_EMPTY");
    }
    Snapshot snap = game.history.back();
    game.history.pop_back();
    restore_snapshot(game, snap);
    return "OK UNDO " + to_string(game.score) + " " + to_string(game.moves) + " " +
        to_string(game.links);
}
