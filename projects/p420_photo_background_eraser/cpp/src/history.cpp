#include "app.hpp"

namespace app {

void historyInit(History &history, std::size_t limit) {
    history.limit = limit;
    history.entries.clear();
    history.entries.reserve(limit);
}

void historyPush(History &history, const Snapshot &snap) {
    history.entries.push_back(snap);
    while (history.entries.size() > history.limit) {
        history.entries.erase(history.entries.begin());
    }
}

bool historyUndo(History &history, Snapshot *out) {
    if (history.entries.empty()) {
        return false;
    }
    *out = history.entries.back();
    history.entries.pop_back();
    return true;
}

Snapshot historyCapture(const Engine &engine) {
    if (!engine.live) {
        return emptySnapshot();
    }
    return captureCanvas(engine.canvas);
}

bool historyRollback(History &history, Engine &engine) {
    Snapshot snap;
    if (!historyUndo(history, &snap)) {
        return false;
    }
    restoreCanvas(engine, snap);
    return true;
}

}  // namespace app
