#include "app.hpp"

#include <cstddef>

static int const STACK_LIMIT = 500;

void History::push(const string &kind, const Trip &trip) {
    Action action;
    action.kind = kind;
    action.snapshot = trip;
    action.active = true;
    entries.push_back(action);
    if (static_cast<int>(entries.size()) > STACK_LIMIT) {
        size_t extra = entries.size() - static_cast<size_t>(STACK_LIMIT);
        entries.erase(entries.begin(), entries.begin() + static_cast<long>(extra));
    }
}

Action History::pop() {
    Action empty;
    empty.kind = "";
    empty.active = false;
    if (entries.empty()) {
        return empty;
    }
    Action last = entries.back();
    entries.pop_back();
    return last;
}

bool History::undo(Store &store, string &affected, string &error) {
    Action entry = pop();
    if (!entry.active) {
        error = "ERR EMPTY";
        return false;
    }
    if (entry.kind == "ADD") {
        store.remove(entry.snapshot.id);
    } else {
        store.put(entry.snapshot);
    }
    affected = entry.snapshot.id;
    error = "";
    return true;
}
