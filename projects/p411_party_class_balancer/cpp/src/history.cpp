#include "app.hpp"
using namespace std;

void historyPush(History &history, const string &action, const ClassRec &rec, bool hasSnapshot) {
    HistoryEntry entry;
    entry.action = action;
    entry.ident = rec.id;
    entry.snapshot = rec;
    entry.hasSnapshot = hasSnapshot;
    history.entries.push_back(entry);
}

bool historyPop(History &history, HistoryEntry &out) {
    if (history.entries.empty()) { return false; }
    out = history.entries.back();
    history.entries.pop_back();
    return true;
}

string handleUndo(Store &store, History &history) {
    HistoryEntry entry;
    if (!historyPop(history, entry)) { return "ERR EMPTY_HISTORY"; }
    if (entry.action == "ADD") { store.remove(entry.ident); }
    else { store.put(entry.snapshot); }
    return "OK UNDO " + entry.action + " " + entry.ident;
}
