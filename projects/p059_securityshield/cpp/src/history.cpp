#include "app.hpp"

void recordUndo(State &state, const std::string &kind, const std::string &devId,
                const std::string &vulnId, int cost) {
    if (static_cast<int>(state.undo.size()) >= MAX_UNDO) {
        state.undo.erase(state.undo.begin());
    }
    UndoEntry entry;
    entry.kind = kind;
    entry.id = devId;
    entry.vid = vulnId;
    entry.cost = cost;
    state.undo.push_back(entry);
}

bool hasUndo(State &state) {
    return !state.undo.empty();
}

std::string undo(State &state) {
    if (!hasUndo(state)) {
        return "";
    }
    UndoEntry entry = state.undo.back();
    state.undo.pop_back();
    std::string kind = entry.kind;
    if (kind == "DEV") {
        dropDevice(state, entry.id);
    } else if (kind == "VULN") {
        dropVuln(state, entry.vid);
    } else if (kind == "PATCH") {
        Vuln *vuln = findVuln(state, entry.vid);
        if (vuln != NULL) {
            vuln->patched = false;
            state.budget += entry.cost;
        }
    } else if (kind == "ACCESS") {
        dropLastAttempt(state, entry.id);
    }
    return kind;
}
