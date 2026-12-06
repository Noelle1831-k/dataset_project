#include "app.hpp"

using namespace std;

void historyRecord(History &history, const UndoAction &action) {
    if ((int)history.actions.size() >= MAX_HISTORY) {
        history.actions.erase(history.actions.begin());
    }
    history.actions.push_back(action);
}

string historyUndo(Store &store, History &history) {
    if (history.actions.empty()) {
        return "ERR EMPTYHIST";
    }
    UndoAction action = history.actions.back();
    history.actions.pop_back();
    if (action.op == 0) {
        Track discarded;
        storeRemoveAt(store, storeFindIndex(store, action.id), discarded);
        return "OK UNDO def";
    }
    if (action.op == 1) {
        Track *track = storeFind(store, action.id);
        if (track != NULL) {
            keyRemove(*track, action.frame);
        }
        return "OK UNDO key";
    }
    if (action.op == 2) {
        if (storeFindIndex(store, action.snapshot.id) < 0) {
            storeAdd(store, action.snapshot);
        }
        return "OK UNDO del";
    }
    return "ERR CMD";
}
