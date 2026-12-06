#include "app.hpp"

#include <algorithm>
#include <map>
#include <vector>

using namespace std;

App new_state() {
    App state;
    return state;
}

Item *get_item(App &state, int id) {
    map<int, Item>::iterator found = state.items.find(id);
    if (found == state.items.end()) {
        return nullptr;
    }
    return &found->second;
}

const Item *get_item(const App &state, int id) {
    map<int, Item>::const_iterator found = state.items.find(id);
    if (found == state.items.end()) {
        return nullptr;
    }
    return &found->second;
}

void delete_item(App &state, int id) {
    state.items.erase(id);
}

vector<int> children_of(const App &state, int id) {
    vector<int> result;
    for (const pair<const int, Item> &entry : state.items) {
        if (entry.second.parent == id) {
            result.push_back(entry.first);
        }
    }
    return result;
}

bool has_children(const App &state, int id) {
    for (const pair<const int, Item> &entry : state.items) {
        if (entry.second.parent == id) {
            return true;
        }
    }
    return false;
}

int depth_of(const App &state, int id) {
    int depth = 1;
    const Item *cursor = get_item(state, id);
    int seen = 0;
    while (cursor != nullptr && cursor->parent != 0 &&
           seen <= static_cast<int>(state.items.size())) {
        cursor = get_item(state, cursor->parent);
        depth += 1;
        seen += 1;
    }
    return depth;
}

Snapshot snapshot(const App &state) {
    Snapshot snap;
    for (const pair<const int, Item> &entry : state.items) {
        snap.items.push_back(entry.second);
    }
    return snap;
}

void restore(App &state, const Snapshot &snap) {
    state.items.clear();
    for (const Item &item : snap.items) {
        state.items[item.id] = item;
    }
}
