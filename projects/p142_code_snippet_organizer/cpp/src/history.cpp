#include "app.hpp"

namespace app {

void History::record(Store &store, const std::string &action) {
    Frame frame;
    frame.action = action;
    frame.state = store.snapshot();
    frames.push_back(frame);
    if (frames.size() > 64) {
        frames.erase(frames.begin());
    }
}

std::string History::undo(Store &store) {
    if (frames.empty()) {
        return "";
    }
    Frame frame = frames.back();
    frames.pop_back();
    store.restore(frame.state);
    return frame.action;
}

int history_depth(const History &history) {
    return static_cast<int>(history.frames.size());
}

}
