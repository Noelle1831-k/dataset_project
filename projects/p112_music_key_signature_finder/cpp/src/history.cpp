#include "app.hpp"

using namespace std;

void record(vector<JournalEntry> &history, const string &action, int ident,
            const vector<int> *notes) {
    JournalEntry entry;
    entry.action = action;
    entry.ident = ident;
    entry.has_notes = notes != nullptr;
    if (notes != nullptr) {
        entry.notes = *notes;
    }
    history.push_back(entry);
}

bool undo(vector<JournalEntry> &history, Store &store, string &action,
          int &ident) {
    if (history.empty()) {
        return false;
    }
    JournalEntry entry = history.back();
    history.pop_back();
    action = entry.action;
    ident = entry.ident;
    vector<int> scratch;
    if (entry.action == "ADD") {
        store.remove(entry.ident, scratch);
    } else if (entry.action == "UPDATE") {
        store.update(entry.ident, entry.notes);
    } else if (entry.action == "DELETE") {
        store.insert(entry.ident, entry.notes);
    } else {
        return false;
    }
    return true;
}

int depth(const vector<JournalEntry> &history) {
    return static_cast<int>(history.size());
}

void clear(vector<JournalEntry> &history) {
    history.clear();
}
