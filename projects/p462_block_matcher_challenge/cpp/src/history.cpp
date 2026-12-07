#include "app.hpp"

using namespace std;

Snapshot makeSnapshot(const Game &game) {
    Snapshot snap;
    snap.board = game.board;
    snap.score = game.score;
    snap.moves = game.moves;
    snap.totalCleared = game.totalCleared;
    snap.maxCombo = game.maxCombo;
    snap.status = game.status;
    snap.validSwaps = game.validSwaps;
    snap.invalidSwaps = game.invalidSwaps;
    snap.colorCounts = game.colorCounts;
    snap.fillId = game.fillId;
    snap.cascadeLen = game.cascades.size();
    return snap;
}

void pushSnapshot(Game &game) {
    game.snapshots.push_back(makeSnapshot(game));
}

void discardLast(Game &game) {
    if (!game.snapshots.empty()) {
        game.snapshots.pop_back();
    }
}

void restoreSnapshot(Game &game, const Snapshot &snap) {
    game.board = snap.board;
    game.score = snap.score;
    game.moves = snap.moves;
    game.totalCleared = snap.totalCleared;
    game.maxCombo = snap.maxCombo;
    game.status = snap.status;
    game.validSwaps = snap.validSwaps;
    game.invalidSwaps = snap.invalidSwaps;
    game.colorCounts = snap.colorCounts;
    game.fillId = snap.fillId;
    game.cascades.resize(snap.cascadeLen);
}

bool undo(Game &game) {
    if (game.snapshots.empty()) {
        return false;
    }
    Snapshot snap = game.snapshots.back();
    game.snapshots.pop_back();
    restoreSnapshot(game, snap);
    return true;
}

void recordCascade(Game &game, int moveNo, int combo, int cleared, int gain) {
    CascadeRecord record;
    record.move = moveNo;
    record.combo = combo;
    record.cleared = cleared;
    record.gain = gain;
    game.cascades.push_back(record);
}
