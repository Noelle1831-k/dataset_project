#include "app.hpp"

History::History() {
    undos = 0;
    steps = 0;
}

void History::clear() {
    records.clear();
    undos = 0;
    steps = 0;
}

bool History::can_push() const {
    return records.size() < 2048;
}

bool History::record_set(int r, int c, int old_value) {
    if (!can_push()) {
        return false;
    }
    records.push_back({"SET", r, c, old_value});
    return true;
}

bool History::record_step(int r, int c, int value) {
    if (!can_push()) {
        return false;
    }
    records.push_back({"STEP", r, c, value});
    steps += 1;
    return true;
}

std::string undo_last(Store &store, History &hist) {
    if (hist.records.empty()) {
        return "ERR HISTORY_EMPTY";
    }
    Action record = hist.records.back();
    hist.records.pop_back();
    if (record.kind == "SET") {
        store.put(record.r, record.c, record.old_value);
    } else {
        store.pop_path();
        hist.steps -= 1;
    }
    hist.undos += 1;
    return record.kind;
}
