#include "app.hpp"

void clear_history(History &history) {
    history.entries.clear();
}

void record_recruit(History &history, int uid) {
    HistoryEntry entry;
    entry.kind = "RECRUIT";
    entry.uid = uid;
    entry.role = "";
    entry.power = 0;
    entry.armor = 0;
    entry.hp = 0;
    entry.deployed = false;
    history.entries.push_back(entry);
}

void record_dismiss(History &history, const Unit &unit) {
    HistoryEntry entry;
    entry.kind = "DISMISS";
    entry.uid = unit.uid;
    entry.role = unit.role;
    entry.power = unit.power;
    entry.armor = unit.armor;
    entry.hp = unit.hp;
    entry.deployed = unit.deployed;
    history.entries.push_back(entry);
}

void record_deploy(History &history, int uid) {
    HistoryEntry entry;
    entry.kind = "DEPLOY";
    entry.uid = uid;
    entry.role = "";
    entry.power = 0;
    entry.armor = 0;
    entry.hp = 0;
    entry.deployed = false;
    history.entries.push_back(entry);
}

bool undo_action(History &history, State &state, std::string &kind, int &uid) {
    if (history.entries.empty()) {
        return false;
    }
    HistoryEntry entry = history.entries.back();
    history.entries.pop_back();
    kind = entry.kind;
    uid = entry.uid;
    if (entry.kind == "RECRUIT") {
        Unit removed;
        remove_unit(state, entry.uid, removed);
        return true;
    }
    if (entry.kind == "DISMISS") {
        Unit unit(entry.uid, entry.role, entry.power, entry.armor, entry.hp);
        unit.deployed = entry.deployed;
        restore_unit(state, unit);
        return true;
    }
    if (entry.kind == "DEPLOY") {
        Unit *unit = find_unit(state, entry.uid);
        if (unit != nullptr) {
            unit->deployed = false;
        }
        return true;
    }
    return false;
}
