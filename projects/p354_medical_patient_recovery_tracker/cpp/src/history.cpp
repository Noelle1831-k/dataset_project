#include "app.hpp"

void history_push(History &history, const Entry &entry) {
    if (static_cast<int>(history.stack.size()) >= MAX_DEPTH) {
        history.stack.erase(history.stack.begin());
        history.dropped += 1;
    }
    history.stack.push_back(entry);
}

std::string history_undo(History &history, Store &store) {
    if (history.stack.empty()) {
        return "ERR EMPTY";
    }
    Entry entry = history.stack.back();
    history.stack.pop_back();
    if (entry.kind == "add") {
        Patient dropped;
        store_remove(store, entry.id, dropped);
        return "";
    }
    if (entry.kind == "del") {
        if (entry.has_record) {
            store_insert(store, entry.record);
        }
        return "";
    }
    if (entry.kind == "set") {
        Patient *current = store_get(store, entry.id);
        if (current == NULL || !entry.has_record) {
            return "ERR NOENT";
        }
        current->name = entry.record.name;
        current->age = entry.record.age;
        current->plan = entry.record.plan;
        current->adh = entry.record.adh;
        current->phy = entry.record.phy;
        current->fol = entry.record.fol;
        return "";
    }
    return "ERR EMPTY";
}

int history_replay(History &history, Store &store, int times) {
    int applied = 0;
    while (applied < times) {
        std::string code = history_undo(history, store);
        if (!code.empty()) {
            break;
        }
        applied += 1;
    }
    return applied;
}
