#include "app.hpp"

Store new_store() {
    Store state;
    state.total_reward = 0;
    state.defeats = 0;
    state.version = 0;
    return state;
}

int threat_score(const Monster &mon) {
    int tenth = mon.hp / 10;
    return mon.atk * 3 + mon.dfn * 2 + mon.tier * 10 + tenth;
}

Monster *store_find(Store &state, int mid) {
    std::map<int, int>::iterator it = state.index.find(mid);
    if (it == state.index.end()) {
        return NULL;
    }
    return &state.items[static_cast<size_t>(it->second)];
}

const Monster *store_find_const(const Store &state, int mid) {
    std::map<int, int>::const_iterator it = state.index.find(mid);
    if (it == state.index.end()) {
        return NULL;
    }
    return &state.items[static_cast<size_t>(it->second)];
}

bool store_insert(Store &state, const Monster &mon) {
    if (store_full(state)) {
        return false;
    }
    state.items.push_back(mon);
    int pos = static_cast<int>(state.items.size()) - 1;
    state.index[mon.mid] = pos;
    return true;
}

bool store_remove(Store &state, int mid) {
    std::map<int, int>::iterator it = state.index.find(mid);
    if (it == state.index.end()) {
        return false;
    }
    int pos = it->second;
    state.items.erase(state.items.begin() + pos);
    state.index.erase(it);
    for (int index = pos; index < static_cast<int>(state.items.size()); index += 1) {
        state.index[state.items[static_cast<size_t>(index)].mid] = index;
    }
    return true;
}

int store_count(const Store &state) {
    return static_cast<int>(state.items.size());
}

bool store_full(const Store &state) {
    return static_cast<int>(state.items.size()) >= CAPACITY;
}
