#include "app.hpp"

#include <cstdio>

bool isAliveUnit(const Unit &unit) {
    return unit.alive && unit.hp > 0;
}

Unit *findUnit(Arena &arena, const std::string &uid) {
    std::unordered_map<std::string, int>::iterator it = arena.index.find(uid);
    if (it == arena.index.end()) {
        return nullptr;
    }
    return &arena.order[static_cast<std::size_t>(it->second)];
}

bool isFullArena(const Arena &arena) {
    return static_cast<int>(arena.order.size()) >= arena.capacity;
}

bool insertUnit(Arena &arena, const Unit &unit) {
    if (findUnit(arena, unit.uid) != nullptr) {
        return false;
    }
    if (isFullArena(arena)) {
        return false;
    }
    int position = static_cast<int>(arena.order.size());
    arena.index[unit.uid] = position;
    arena.order.push_back(unit);
    return true;
}

Snapshot takeSnapshot(const Arena &arena) {
    Snapshot snap;
    snap.units = arena.order;
    snap.damageTotal = arena.damageTotal;
    snap.capacity = arena.capacity;
    return snap;
}

void applySnapshot(Arena &arena, const Snapshot &snap) {
    arena.capacity = snap.capacity;
    arena.damageTotal = snap.damageTotal;
    arena.order = snap.units;
    arena.index.clear();
    for (std::size_t i = 0; i < arena.order.size(); i += 1) {
        arena.index[arena.order[i].uid] = static_cast<int>(i);
    }
}

std::vector<std::string> cmdInit(Arena &arena, History &history,
                                 const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int capacity = 0;
    if (!parseRanged(tokens[1], 1, 500, capacity)) {
        out.push_back("ERR ARG");
        return out;
    }
    arena.capacity = capacity;
    arena.order.clear();
    arena.index.clear();
    arena.damageTotal = 0;
    arena.initialized = true;
    history.clear();
    out.push_back("OK INIT " + std::to_string(capacity));
    return out;
}
