#include "app.hpp"

History::History() : limit(40) {}

bool History::empty() const {
    return frames.empty();
}

void History::dropOldest() {
    if (frames.empty()) {
        return;
    }
    frames.erase(frames.begin());
}

void History::record(const std::string &label, Store &store) {
    if (limit == 0) {
        return;
    }
    frames.push_back(std::make_pair(label, store.snapshot()));
    while (frames.size() > limit) {
        dropOldest();
    }
}

bool History::undo(Store &store, std::string &label) {
    if (empty()) {
        return false;
    }
    std::pair<std::string, Snapshot> frame = frames.back();
    frames.pop_back();
    store.restore(frame.second);
    label = frame.first;
    return true;
}
