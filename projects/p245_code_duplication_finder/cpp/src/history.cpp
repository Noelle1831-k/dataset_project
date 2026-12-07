#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

void recordHistory(Store &store, const string &kind, const Block &oldBlock) {
    store.history.push_back(HistoryEntry{kind, cloneBlock(oldBlock)});
    while (static_cast<int>(store.history.size()) > MAX_HISTORY) {
        store.history.erase(store.history.begin());
    }
}

bool undo(Store &store, string &message) {
    if (store.history.empty()) {
        return false;
    }
    HistoryEntry entry = store.history.back();
    store.history.pop_back();
    if (entry.kind == "ADD") {
        removeBlock(store, entry.old.id);
    } else if (entry.kind == "UPDATE") {
        replaceBlock(store, cloneBlock(entry.old));
    } else if (entry.kind == "DELETE") {
        insertBlock(store, cloneBlock(entry.old));
    }
    message = "OK UNDO " + entry.kind + " " + to_string(entry.old.id);
    return true;
}
