#include "app.hpp"

using namespace std;

void History::record(const string &command, const Store &store) {
    if (static_cast<int>(entries.size()) >= HISTORY_CAP) {
        entries.erase(entries.begin());
    }
    HistoryEntry entry;
    entry.command = command;
    entry.state = store.snapshot();
    entries.push_back(entry);
}

bool History::undo(Store &store, string &command) {
    if (entries.empty()) {
        return false;
    }
    HistoryEntry entry = entries.back();
    entries.pop_back();
    store.restore(entry.state);
    command = entry.command;
    return true;
}

int History::depth() const {
    return static_cast<int>(entries.size());
}
