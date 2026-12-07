#include "app.hpp"

namespace app {

void storeInit(Store &store, size_t capacity) {
    store.items.clear();
    store.capacity = capacity;
    store.seq = 0;
    store.commands = 0;
}

size_t storeCount(const Store &store) {
    return store.items.size();
}

Ticket *storeFind(Store &store, const std::string &tid) {
    for (size_t i = 0; i < store.items.size(); i += 1) {
        if (store.items[i].tid == tid) {
            return &store.items[i];
        }
    }
    return NULL;
}

bool storeAdd(Store &store, const Ticket &item) {
    if (store.items.size() >= store.capacity) {
        return false;
    }
    store.items.push_back(item);
    store.seq += 1;
    return true;
}

int storeRemoveState(Store &store, const std::string &state) {
    std::vector<Ticket> kept;
    int removed = 0;
    for (size_t i = 0; i < store.items.size(); i += 1) {
        const Ticket &item = store.items[i];
        if (item.state == state) {
            removed += 1;
        } else {
            kept.push_back(item);
        }
    }
    store.items = kept;
    return removed;
}

std::vector<Ticket> storeSnapshot(const Store &store) {
    std::vector<Ticket> snapshot;
    for (size_t i = 0; i < store.items.size(); i += 1) {
        snapshot.push_back(store.items[i]);
    }
    return snapshot;
}

void storeRestore(Store &store, const std::vector<Ticket> &snapshot) {
    store.items = snapshot;
}

}  // namespace app
