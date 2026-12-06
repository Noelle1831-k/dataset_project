#include "app.hpp"

namespace gfx {

History::History(Store *target) {
    store = target;
}

void History::push() {
    std::vector<Layer> frame = store->capture();
    if (frames.size() >= MAX_HISTORY) {
        frames.erase(frames.begin());
    }
    frames.push_back(frame);
}

bool History::drop() {
    if (frames.empty()) {
        return false;
    }
    frames.pop_back();
    return true;
}

bool History::canUndo() const {
    return !frames.empty();
}

bool History::undo() {
    if (frames.empty()) {
        return false;
    }
    std::vector<Layer> frame = frames.back();
    frames.pop_back();
    store->restore(frame);
    return true;
}

void History::clear() {
    frames.clear();
}

std::size_t History::depth() const {
    return frames.size();
}

}
