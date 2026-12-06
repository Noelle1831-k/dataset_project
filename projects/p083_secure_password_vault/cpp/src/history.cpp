#include "app.hpp"

Action::Action() : eid(0), has_snapshot(false) {
}

Action::Action(const string &action_kind, int id, const Entry &copy, bool exists)
    : kind(action_kind), eid(id), snapshot(copy), has_snapshot(exists) {
}

History::History() {
}

void History::push(const string &kind, int eid, const Entry &snapshot, bool has_snapshot) {
    Action action(kind, eid, snapshot, has_snapshot);
    actions.push_back(action);
    if (static_cast<int>(actions.size()) > HISTORY_LIMIT) {
        actions.erase(actions.begin());
    }
}

bool History::pop(Action &out) {
    if (actions.empty()) {
        return false;
    }
    out = actions.back();
    actions.pop_back();
    return true;
}

int History::depth() const {
    return static_cast<int>(actions.size());
}

vector<string> undoLast(Store &store, History &history) {
    Action action;
    if (!history.pop(action)) {
        return vector<string>(1, "ERR NOHIST");
    }
    if (action.kind == "ADD") {
        bool found = false;
        store.dropEntry(action.eid, found);
        (void)found;
    } else if (action.kind == "DEL") {
        if (action.has_snapshot) {
            store.restoreEntry(action.snapshot);
        }
    } else {
        Entry *entry = store.findEntry(action.eid);
        if (entry == NULL) {
            return vector<string>(1, "ERR NOID");
        }
        entry->password = action.snapshot.password;
        entry->score = action.snapshot.score;
        entry->grade = action.snapshot.grade;
    }
    string line = "OK UNDO " + action.kind + " " + to_string(action.eid);
    return vector<string>(1, line);
}
