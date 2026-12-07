#include "app.hpp"
using namespace std;

int depth(const Game &game) {
    return (int)game.history.size();
}

void record(Game &game, const string &name) {
    if (depth(game) >= HISTORY_LIMIT) {
        game.history.erase(game.history.begin());
    }
    Snapshot saved = snapshot_of(game, name);
    game.history.push_back(saved);
}

bool undo(Game &game, string &name) {
    if (depth(game) == 0) {
        return false;
    }
    Snapshot saved = game.history.back();
    game.history.pop_back();
    name = saved.name;
    restore(game, saved);
    return true;
}

void clear(Game &game) {
    while (depth(game) > 0) {
        game.history.pop_back();
    }
}
