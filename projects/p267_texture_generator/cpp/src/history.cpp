#include "app.hpp"

namespace tg {

void History::record(const std::string &id, const Layer *previous) {
    Snapshot entry;
    entry.id = id;
    entry.created = (previous == NULL);
    if (previous != NULL) {
        entry.prev = previous->clone();
    }
    entries.push_back(entry);
    if (entries.size() > 4096) {
        entries.erase(entries.begin());
    }
}

int History::depth() const {
    return static_cast<int>(entries.size());
}

bool History::canUndo(int count) const {
    return count >= 1 && count <= depth();
}

int History::undo(Store &store, int count) {
    int done = 0;
    while (done < count && !entries.empty()) {
        Snapshot entry = entries.back();
        entries.pop_back();
        if (entry.created) {
            store.remove(entry.id);
        } else {
            store.layers[entry.id] = entry.prev;
            if (!store.has(entry.id)) {
                store.order.push_back(entry.id);
            }
        }
        done += 1;
    }
    return done;
}

}
