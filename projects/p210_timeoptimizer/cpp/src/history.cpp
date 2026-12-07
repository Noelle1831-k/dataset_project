#include "app.hpp"

void History::record(const Store &source) {
    if (frames.size() >= static_cast<std::size_t>(CAP_HISTORY)) {
        frames.erase(frames.begin());
    }
    frames.push_back(source);
}

bool History::can_undo() const {
    return !frames.empty();
}

bool History::undo(Store &target) {
    if (frames.empty()) {
        return false;
    }
    Store frame = frames.back();
    frames.pop_back();
    target = frame;
    return true;
}

std::size_t History::depth() const {
    return frames.size();
}
