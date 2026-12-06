#include "app.hpp"

History::History() : cap(32) {
}

bool History::has_history() const {
    return !items.empty();
}

int History::push(const Store &store) {
    if (static_cast<int>(items.size()) >= cap) {
        items.erase(items.begin());
    }
    items.push_back(store.events);
    return static_cast<int>(items.size());
}

int History::pop(Store &store) {
    if (items.empty()) {
        return -1;
    }
    store.events = items.back();
    items.pop_back();
    return static_cast<int>(store.events.size());
}
