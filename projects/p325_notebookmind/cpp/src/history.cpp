#include "app.hpp"

using namespace std;

string undoLast(Store &store) {
    if (store.history.empty()) {
        return "ERR EMPTY_HISTORY";
    }
    HistoryEntry entry = store.history.back();
    store.history.pop_back();
    string action = entry.action;
    if (action == "CREATE") {
        Idea removed;
        removeIdea(store, entry.idea.id, removed);
    } else if (action == "UPDATE") {
        restoreIdea(store, entry.old);
    } else if (action == "DELETE") {
        restoreIdea(store, entry.idea);
    } else if (action == "LINK") {
        if (entry.existed) {
            setLink(store, entry.left, entry.right, entry.oldStrength);
        } else {
            removeLink(store, entry.left, entry.right);
        }
    } else {
        return "ERR CMD";
    }
    return "OK UNDO " + action;
}
