#include "app.hpp"

void History::clear() {
    stack.clear();
    journal.clear();
}

int History::size() {
    return static_cast<int>(stack.size());
}

void History::push(const string &label, const Snapshot &snap) {
    stack.push_back(snap);
    journal.push_back(label);
    while (static_cast<int>(stack.size()) > HISTORY_LIMIT) {
        stack.erase(stack.begin());
        journal.erase(journal.begin());
    }
}

bool History::pop(Snapshot &out) {
    if (stack.empty()) {
        return false;
    }
    out = stack.back();
    stack.pop_back();
    if (!journal.empty()) {
        journal.pop_back();
    }
    return true;
}

vector<string> History::labels() {
    return journal;
}

vector<string> undo_command(Store &store, History &hist) {
    Snapshot snap;
    vector<string> out;
    if (!hist.pop(snap)) {
        out.push_back("ERR UNDO");
        return out;
    }
    store.restore(snap);
    out.push_back("OK UNDO " + to_string(hist.size()));
    return out;
}
