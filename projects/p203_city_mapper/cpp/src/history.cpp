#include "app.hpp"

#include <vector>

using namespace std;

static const int KIND_ADD = 0;
static const int KIND_UPD = 1;
static const int KIND_DEL = 2;

void historyRecordAdd(History &history, const Leg &leg) {
    HistoryEntry entry;
    entry.kind = KIND_ADD;
    entry.legId = leg.id;
    entry.snapshot = leg;
    entry.oldDist = leg.dist;
    entry.oldDur = leg.dur;
    history.stack.push_back(entry);
}

void historyRecordUpdate(History &history, const Leg &leg) {
    HistoryEntry entry;
    entry.kind = KIND_UPD;
    entry.legId = leg.id;
    entry.oldDist = leg.dist;
    entry.oldDur = leg.dur;
    history.stack.push_back(entry);
}

void historyRecordDelete(History &history, const Leg &leg) {
    HistoryEntry entry;
    entry.kind = KIND_DEL;
    entry.legId = leg.id;
    entry.snapshot = leg;
    entry.oldDist = leg.dist;
    entry.oldDur = leg.dur;
    history.stack.push_back(entry);
}

bool historyUndo(History &history, Store &store, int &outId) {
    if (history.stack.empty()) {
        return false;
    }
    HistoryEntry entry = history.stack.back();
    history.stack.pop_back();
    if (entry.kind == KIND_ADD) {
        storeDrop(store, entry.legId);
    } else if (entry.kind == KIND_UPD) {
        storeTouch(store, entry.legId, entry.oldDist, entry.oldDur);
    } else if (entry.kind == KIND_DEL) {
        if (storeFind(store, entry.legId) == nullptr) {
            storeRestore(store, entry.snapshot);
        }
    }
    outId = entry.legId;
    return true;
}
