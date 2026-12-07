#include "app.hpp"

using namespace std;

Media *findMedia(Store &store, const string &id) {
    for (size_t i = 0; i < store.items.size(); ++i) {
        if (store.items[i].id == id) {
            return &store.items[i];
        }
    }
    return nullptr;
}

string nameOwner(Store &store, const string &name, const string &skipId) {
    for (size_t i = 0; i < store.items.size(); ++i) {
        Media &rec = store.items[i];
        if (rec.name == name && rec.id != skipId) {
            return rec.id;
        }
    }
    return string();
}

void insertMedia(Store &store, const Media &rec) {
    if (static_cast<int>(store.items.size()) >= store.limit) {
        throw Reject{"FULL"};
    }
    store.items.push_back(rec);
}

bool removeMedia(Store &store, const string &id) {
    for (size_t i = 0; i < store.items.size(); ++i) {
        if (store.items[i].id == id) {
            store.items.erase(store.items.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

vector<Media> snapshotStore(Store &store) {
    vector<Media> copy;
    copy.reserve(store.items.size());
    for (size_t i = 0; i < store.items.size(); ++i) {
        copy.push_back(store.items[i]);
    }
    return copy;
}

void restoreStore(Store &store, const vector<Media> &snap) {
    store.items.clear();
    store.items.reserve(snap.size());
    for (size_t i = 0; i < snap.size(); ++i) {
        store.items.push_back(snap[i]);
    }
}

vector<Media> sortedItems(Store &store) {
    vector<Media> pool = store.items;
    sort(pool.begin(), pool.end(), [](const Media &left, const Media &right) {
        return left.id < right.id;
    });
    return pool;
}

vector<Media> byKind(Store &store, const string &kind) {
    vector<Media> pool = sortedItems(store);
    if (kind == "ALL") {
        return pool;
    }
    vector<Media> hits;
    for (size_t i = 0; i < pool.size(); ++i) {
        if (pool[i].kind == kind) {
            hits.push_back(pool[i]);
        }
    }
    return hits;
}

int kindCount(Store &store, const string &kind) {
    int total = 0;
    for (size_t i = 0; i < store.items.size(); ++i) {
        if (store.items[i].kind == kind) {
            total += 1;
        }
    }
    return total;
}
