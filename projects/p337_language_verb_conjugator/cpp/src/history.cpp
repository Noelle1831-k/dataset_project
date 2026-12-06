#include "app.hpp"

Frame::Frame() : op(""), id(""), had_prev(false), prev() {
}

History::History() : frames(), depth_limit(4096) {
}

bool History::record(const Frame &frame) {
    if (frames.size() >= static_cast<size_t>(depth_limit)) {
        frames.erase(frames.begin());
    }
    frames.push_back(frame);
    return true;
}

bool History::empty() const {
    return frames.empty();
}

int History::size() const {
    return static_cast<int>(frames.size());
}

bool History::undo(Store &store, Frame &restored) {
    if (frames.empty()) {
        return false;
    }
    const Frame entry = frames.back();
    frames.pop_back();
    if (entry.had_prev) {
        store.put(entry.prev);
    } else {
        store.remove(entry.id);
    }
    restored = entry;
    return true;
}

void History::drain() {
    while (!empty()) {
        frames.pop_back();
    }
}
