#include "app.hpp"

using namespace std;

History::History() {
    seq = 0;
}

Entry &History::record(const string &kind, const string &name, bool existed, long long previous) {
    seq += 1;
    Entry entry;
    entry.seq = seq;
    entry.kind = kind;
    entry.name = name;
    entry.existed = existed;
    entry.prev = previous;
    entry.text = "";
    entries.push_back(entry);
    return entries.back();
}

bool History::annotate(const string &text) {
    if (entries.empty()) {
        return false;
    }
    entries.back().text = text;
    return true;
}

int History::size() const {
    return (int)entries.size();
}

vector<Entry> History::tail(int limit) const {
    vector<Entry> out;
    int total = (int)entries.size();
    if (total == 0 || limit <= 0) {
        return out;
    }
    int start = total - limit;
    if (start < 0) {
        start = 0;
    }
    for (int i = start; i < total; i += 1) {
        out.push_back(entries[i]);
    }
    return out;
}

bool History::undo(Store &store, string &kind, string &name) {
    if (entries.empty()) {
        return false;
    }
    Entry entry = entries.back();
    entries.pop_back();
    if (entry.existed) {
        store.put(entry.name, entry.prev);
    } else {
        store.remove(entry.name);
    }
    kind = entry.kind;
    name = entry.name;
    return true;
}
