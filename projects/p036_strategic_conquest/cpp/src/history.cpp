#include "app.hpp"

void history_clear(Game &game) {
    game.history.clear();
}

void history_push(Game &game) {
    if (static_cast<int>(game.history.size()) >= HISTORY_CAPACITY) {
        game.history.erase(game.history.begin());
    }
    Snapshot snap;
    snap.count = game.count;
    snap.empire_count = static_cast<int>(game.empires.size());
    snap.tick = game.tick;
    for (std::size_t i = 0; i < game.territories.size(); ++i) {
        snap.troops.push_back(game.territories[i].troops);
        snap.owners.push_back(game.territories[i].owner);
    }
    for (std::size_t i = 0; i < game.empires.size(); ++i) {
        snap.gold.push_back(game.empires[i].gold);
    }
    game.history.push_back(snap);
}

static void restore(Game &game, const Snapshot &snap) {
    if (static_cast<int>(game.territories.size()) != snap.count) {
        game.reset(snap.count);
    }
    game.tick = snap.tick;
    for (int i = 0; i < snap.count; ++i) {
        game.territories[i].troops = snap.troops[i];
        game.territories[i].owner = snap.owners[i];
    }
    while (static_cast<int>(game.empires.size()) > snap.empire_count) {
        game.empires.pop_back();
    }
    for (std::size_t i = 0; i < game.empires.size(); ++i) {
        game.empires[i].gold = snap.gold[i];
    }
    game.ready = true;
}

bool history_undo(Game &game, int steps) {
    if (static_cast<int>(game.history.size()) < steps) {
        return false;
    }
    for (int i = 0; i < steps; ++i) {
        Snapshot snap = game.history.back();
        game.history.pop_back();
        restore(game, snap);
    }
    return true;
}
