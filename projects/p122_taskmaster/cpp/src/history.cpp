#include "app.hpp"

int History::size() const {
    return static_cast<int>(frames.size());
}

void History::clear() {
    frames.clear();
}

void History::record(const std::vector<Task> &snapshot) {
    if (static_cast<int>(frames.size()) >= 100) {
        frames.erase(frames.begin());
    }
    frames.push_back(snapshot);
}

bool History::undo(std::vector<Task> &snapshot) {
    if (frames.empty()) {
        return false;
    }
    snapshot = frames.back();
    frames.pop_back();
    return true;
}

int History::peek_size() const {
    if (frames.empty()) {
        return 0;
    }
    return static_cast<int>(frames.back().size());
}
