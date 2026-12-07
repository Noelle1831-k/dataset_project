#include "app.hpp"

UndoStack::UndoStack(int limit_value) : limit(limit_value) {
}

void UndoStack::clear() {
    items.clear();
}

Snapshot UndoStack::capture(const Game &game) const {
    Snapshot snapshot;
    snapshot.base = game.base;
    snapshot.energy = game.energy;
    snapshot.ammo = game.ammo;
    snapshot.capacity = game.capacity;
    snapshot.aliens = game.aliens;
    snapshot.kills = game.kills;
    snapshot.breaches = game.breaches;
    snapshot.score = game.score;
    snapshot.over = game.over;
    return snapshot;
}

void UndoStack::push(const Snapshot &snapshot) {
    items.push_back(snapshot);
    if (static_cast<int>(items.size()) > limit) {
        items.erase(items.begin());
    }
}

bool UndoStack::undo(Game &game) {
    if (items.empty()) {
        return false;
    }
    Snapshot snapshot = items.back();
    items.pop_back();
    game.base = snapshot.base;
    game.energy = snapshot.energy;
    game.ammo = snapshot.ammo;
    game.capacity = snapshot.capacity;
    game.aliens = snapshot.aliens;
    game.kills = snapshot.kills;
    game.breaches = snapshot.breaches;
    game.score = snapshot.score;
    game.over = snapshot.over;
    return true;
}

std::size_t UndoStack::depth() const {
    return items.size();
}

std::string undo(Game &game, UndoStack &stack) {
    if (!stack.undo(game)) {
        return "ERR HIST";
    }
    return "OK UNDO depth=" + std::to_string(stack.depth());
}
