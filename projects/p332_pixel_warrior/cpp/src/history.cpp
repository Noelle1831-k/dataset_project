#include "app.hpp"

void historyPush(UndoLog &log, const Snapshot &snap, const std::string &verb) {
    HistoryFrame frame;
    frame.snapshot = snap;
    frame.verb = verb;
    log.frames.push_back(frame);
    while (static_cast<int>(log.frames.size()) > HISTORY_LIMIT) {
        log.frames.erase(log.frames.begin());
    }
}

bool historyPop(UndoLog &log, Snapshot &snap, std::string &verb) {
    if (log.frames.empty()) {
        return false;
    }
    HistoryFrame frame = log.frames.back();
    snap = frame.snapshot;
    verb = frame.verb;
    log.frames.pop_back();
    return true;
}

int historyDepth(const UndoLog &log) {
    return static_cast<int>(log.frames.size());
}

void historyClear(UndoLog &log) {
    log.frames.clear();
}
