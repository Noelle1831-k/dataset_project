#include "app.hpp"


void record_add(Store &state, const string &body_id) {
    HistEntry entry;
    entry.kind = "add";
    entry.id = body_id;
    entry.has_body = false;
    state.history.push_back(entry);
}

void record_update(Store &state, const Body &body) {
    HistEntry entry;
    entry.kind = "update";
    entry.id = body.id;
    entry.body = snapshot(body);
    entry.has_body = true;
    state.history.push_back(entry);
}

void record_delete(Store &state, const Body &body) {
    HistEntry entry;
    entry.kind = "delete";
    entry.id = body.id;
    entry.body = snapshot(body);
    entry.has_body = true;
    state.history.push_back(entry);
}

int stack_depth(const Store &state) {
    return static_cast<int>(state.history.size());
}

string undo(Store &state) {
    if (state.history.empty()) {
        return "";
    }
    HistEntry entry = state.history.back();
    state.history.pop_back();
    if (entry.kind == "add") {
        remove_body(state, entry.id);
    } else {
        state.bodies[entry.id] = snapshot(entry.body);
    }
    return entry.kind;
}
