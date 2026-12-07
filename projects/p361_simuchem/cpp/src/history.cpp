#include "app.hpp"

void historyInit(History &hist) {
    hist.stack.clear();
    hist.limit = 1024;
}

void historyClear(History &hist) {
    hist.stack.clear();
}

int historyDepth(const History &hist) {
    return (int)hist.stack.size();
}

static void pushEntry(History &hist, const HistoryEntry &entry) {
    if ((int)hist.stack.size() >= hist.limit) {
        hist.stack.erase(hist.stack.begin());
    }
    hist.stack.push_back(entry);
}

void recordSpeciesChange(History &hist, const string &sid, const Species *previous) {
    HistoryEntry entry;
    entry.kind = "SPECIES";
    entry.sid = sid;
    entry.hasPrevious = previous != NULL;
    if (previous != NULL) {
        entry.previous = *previous;
    }
    entry.runId = 0;
    pushEntry(hist, entry);
}

void recordRunChange(History &hist, const RunRecord &rec) {
    HistoryEntry entry;
    entry.kind = "RUN";
    entry.sid = "";
    entry.hasPrevious = false;
    entry.runId = rec.runId;
    pushEntry(hist, entry);
}

bool undoLast(Store &st, History &hist, string &kind) {
    if (hist.stack.size() == 0) {
        return false;
    }
    HistoryEntry entry = hist.stack.back();
    hist.stack.pop_back();
    if (entry.kind == "RUN") {
        RunRecord removed;
        if (!popRun(st, removed)) {
            return false;
        }
        kind = "RUN";
        return true;
    }
    if (entry.hasPrevious) {
        putSpecies(st, entry.previous);
    } else {
        removeSpecies(st, entry.sid);
    }
    kind = "SPECIES";
    return true;
}
