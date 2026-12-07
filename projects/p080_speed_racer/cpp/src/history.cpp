#include "app.hpp"

History::History() {}

int History::depth() const {
    return (int)frames.size();
}

bool History::can_undo() const {
    return !frames.empty();
}

void History::push(const State &state) {
    if ((int)frames.size() >= MAX_UNDO) {
        frames.erase(frames.begin());
    }
    frames.push_back(state);
}

void History::undo(State &state) {
    if (frames.empty()) {
        return;
    }
    state = frames.back();
    frames.pop_back();
}

void History::clear() {
    frames.clear();
}
