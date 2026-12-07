#include "app.hpp"

Frame::Frame(const std::string &newAction, const std::map<std::string, Item> &newData)
    : action(newAction), data(newData) {
}

History::History(int newLimit) : limit(newLimit), frames() {
}

void History::record(const Store &store, const std::string &action) {
    std::map<std::string, Item> data = store.cloneData();
    frames.push_back(Frame(action, data));
    if (static_cast<int>(frames.size()) > limit) {
        frames.erase(frames.begin());
    }
}

int History::size() const {
    return static_cast<int>(frames.size());
}

std::string History::undo(Store &store) {
    if (frames.empty()) {
        return std::string();
    }
    Frame frame = frames.back();
    frames.pop_back();
    store.restoreData(frame.data);
    return frame.action;
}

void History::clear() {
    frames.clear();
}
