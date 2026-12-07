#include "app.hpp"

History::History() : capacity(64) {}

void pushHistory(History &history, const std::string &label, const State &snapshot) {
    if (history.entries.size() >= history.capacity) {
        history.entries.erase(history.entries.begin());
    }
    Snapshot item;
    item.label = label;
    item.state = snapshot;
    history.entries.push_back(item);
}

bool popHistory(History &history, std::string &label, State &snapshot) {
    if (history.entries.empty()) {
        return false;
    }
    Snapshot item = history.entries.back();
    history.entries.pop_back();
    label = item.label;
    snapshot = item.state;
    return true;
}

int historyDepth(const History &history) {
    return static_cast<int>(history.entries.size());
}
