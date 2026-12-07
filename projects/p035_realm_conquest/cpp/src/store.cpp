#include "app.hpp"

Store::Store() {
    active = false;
    turn = 0;
}

void Store::reset() {
    active = true;
    realms.clear();
    history.clear();
    turn = 0;
}

Realm *Store::find(int rid) {
    for (int i = 0; i < static_cast<int>(realms.size()); i += 1) {
        if (realms[i].rid == rid) {
            return &realms[i];
        }
    }
    return nullptr;
}

bool Store::add(const Realm &realm) {
    if (realms.size() >= 600) {
        return false;
    }
    realms.push_back(realm);
    return true;
}

void Store::remember() {
    if (history.size() >= 1000) {
        history.erase(history.begin());
    }
    Snapshot saved;
    saved.turn = turn;
    saved.realms = realms;
    history.push_back(saved);
}

bool Store::restore() {
    if (history.empty()) {
        return false;
    }
    Snapshot saved = history.back();
    history.pop_back();
    turn = saved.turn;
    realms = saved.realms;
    return true;
}
