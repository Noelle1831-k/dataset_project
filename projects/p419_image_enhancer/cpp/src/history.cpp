#include "app.hpp"

using namespace std;

long long History::size() const {
    return static_cast<long long>(entries.size());
}

void History::record(const string &iid, const Image *previous) {
    if (entries.size() >= static_cast<size_t>(MAX_HISTORY)) {
        entries.erase(entries.begin());
    }
    Entry entry;
    entry.iid = iid;
    entry.present = previous != nullptr;
    if (entry.present) {
        entry.previous = previous->clone();
    }
    entries.push_back(entry);
}

int History::undo(int count, Store &store) {
    int actual = 0;
    while (actual < count && !entries.empty()) {
        Entry entry = entries.back();
        entries.pop_back();
        store.images.erase(entry.iid);
        if (entry.present) {
            store.images[entry.iid] = entry.previous;
        }
        actual += 1;
    }
    return actual;
}
