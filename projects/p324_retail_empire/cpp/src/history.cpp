#include "app.hpp"

void pushSnapshot(History &history, const Store &store) {
    if (history.frames.size() >= static_cast<std::size_t>(HISTORY_LIMIT)) {
        history.frames.erase(history.frames.begin());
    }
    history.frames.push_back(store);
}

bool rollback(History &history, Store &store) {
    if (history.frames.empty()) {
        return false;
    }
    store = history.frames.back();
    history.frames.pop_back();
    return true;
}

int historyDepth(const History &history) {
    return static_cast<int>(history.frames.size());
}

void clearHistory(History &history) {
    history.frames.clear();
}
