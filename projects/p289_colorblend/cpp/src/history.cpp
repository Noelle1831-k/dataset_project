#include "app.hpp"

History::History() {
}

void History::push(const std::vector<Stop> &snapshot) {
    if (frames.size() >= 128) {
        frames.erase(frames.begin());
    }
    frames.push_back(snapshot);
}

int History::undo(Store &store) {
    if (frames.empty()) {
        return -1;
    }
    std::vector<Stop> snapshot = frames.back();
    frames.pop_back();
    store.restore(snapshot);
    return static_cast<int>(frames.size());
}

void History::clear() {
    frames.clear();
}

std::size_t History::depth() const {
    return frames.size();
}

std::string undo_last(Store &store, History &history) {
    int remaining = history.undo(store);
    if (remaining < 0) {
        return "ERR EMPTY";
    }
    return "OK UNDO " + std::to_string(remaining);
}
