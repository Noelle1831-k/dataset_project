#include "app.hpp"

static const int MAX_DEPTH = 20;

History::History() {
}

void History::clear() {
    frames.clear();
}

int History::depth() const {
    return static_cast<int>(frames.size());
}

void History::push(const Empire &emp) {
    frames.push_back(capture(emp));
    while (static_cast<int>(frames.size()) > MAX_DEPTH) {
        frames.erase(frames.begin());
    }
}

int History::undo(Empire &emp) {
    if (frames.empty()) {
        return -1;
    }
    Snapshot snap = frames.back();
    frames.pop_back();
    restore(emp, snap);
    return static_cast<int>(frames.size());
}
