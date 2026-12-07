#include "app.hpp"

void history_push(History &history, const std::string &op, const std::string &id,
                  const Item *previous) {
    Snapshot snapshot;
    snapshot.op = op;
    snapshot.id = id;
    if (previous == NULL) {
        snapshot.has_previous = false;
        snapshot.previous = Item();
    } else {
        snapshot.has_previous = true;
        snapshot.previous = *previous;
    }
    history.stack.push_back(snapshot);
}

bool history_pop(History &history, Snapshot &out) {
    if (history.stack.empty()) {
        return false;
    }
    out = history.stack.back();
    history.stack.pop_back();
    return true;
}
