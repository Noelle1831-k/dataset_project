#include "app.hpp"

using namespace std;

void record_add(History &history, int ident) {
    Action action;
    action.kind = "ADD";
    action.index = -1;
    action.entity.id = ident;
    action.entity.kind = "";
    action.entity.habitat = "";
    action.entity.rarity = 0;
    action.entity.count = 0;
    action.entity.name = "";
    history.stack.push_back(action);
}

void record_update(History &history, int index, const Entity &before) {
    Action action;
    action.kind = "UPDATE";
    action.index = index;
    action.entity = before;
    history.stack.push_back(action);
}

void record_delete(History &history, int index, const Entity &before) {
    Action action;
    action.kind = "DEL";
    action.index = index;
    action.entity = before;
    history.stack.push_back(action);
}

bool undo_last(History &history, Store &store, string &kind) {
    if (history.stack.empty()) {
        return false;
    }
    Action action = history.stack.back();
    history.stack.pop_back();
    if (action.kind == "ADD") {
        int index = find_index(store, action.entity.id);
        if (index >= 0) {
            Entity removed;
            remove_index(store, index, removed);
        }
        kind = "ADD";
        return true;
    }
    if (action.kind == "UPDATE") {
        int index = find_index(store, action.entity.id);
        if (index >= 0) {
            replace_index(store, index, action.entity);
        } else {
            insert_index(store, action.index, action.entity);
        }
        kind = "UPDATE";
        return true;
    }
    insert_index(store, action.index, action.entity);
    kind = "DEL";
    return true;
}
