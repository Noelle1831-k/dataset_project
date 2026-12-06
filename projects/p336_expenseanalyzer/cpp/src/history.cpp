#include "app.hpp"

void historyInit(History &hist) {
    hist.capacity = 100;
    hist.frames.clear();
}

void historyPush(History &hist, const Snapshot &snap) {
    if (hist.frames.size() >= hist.capacity && !hist.frames.empty()) {
        hist.frames.erase(hist.frames.begin());
    }
    hist.frames.push_back(snap);
}

bool historyPop(History &hist, Snapshot &out) {
    if (hist.frames.empty()) {
        return false;
    }
    out = hist.frames.back();
    hist.frames.pop_back();
    return true;
}

size_t historyDepth(const History &hist) {
    return hist.frames.size();
}
