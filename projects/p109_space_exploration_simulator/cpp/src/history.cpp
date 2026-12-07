#include "app.hpp"

void pushHistory(Game &game) {
    const size_t maxUndo = 512;
    if (game.past.size() >= maxUndo) {
        game.past.erase(game.past.begin());
    }
    game.past.push_back(makeSnapshot(game));
}

string cmdUndo(Game &game) {
    if (!game.ready) {
        return "ERR STATE";
    }
    if (game.past.empty()) {
        return "ERR HISTORY";
    }
    Snapshot snap = game.past.back();
    game.past.pop_back();
    restoreSnapshot(game, snap);
    return "OK UNDO tick=" + to_string(game.tick) + " credits=" +
           to_string(game.credits) + " ships=" + to_string(game.ships.size()) +
           " colonies=" + to_string(game.colonies.size());
}
