#include "app.hpp"

using namespace std;

int History::size() const {
    return static_cast<int>(changes.size());
}

void History::record_add(const Event &event) {
    Change change;
    change.kind = 0;
    change.ident = event.ident;
    change.next = event;
    changes.push_back(change);
}

void History::record_update(const Event &before, const Event &after) {
    Change change;
    change.kind = 1;
    change.ident = after.ident;
    change.previous = before;
    change.next = after;
    changes.push_back(change);
}

void History::record_delete(const Event &event) {
    Change change;
    change.kind = 2;
    change.ident = event.ident;
    change.previous = event;
    changes.push_back(change);
}

int History::undo(Store &store) {
    if (changes.empty()) {
        return 0;
    }
    Change change = changes.back();
    changes.pop_back();
    if (change.kind == 0) {
        store.remove_event(change.ident);
    } else if (change.kind == 1) {
        store.replace_event(change.previous);
    } else if (change.kind == 2) {
        store.add_event(change.previous);
    }
    return change.ident;
}
