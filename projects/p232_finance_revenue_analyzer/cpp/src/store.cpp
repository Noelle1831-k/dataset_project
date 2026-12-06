#include "app.hpp"

using namespace std;

void storeInit(Store &store) {
    store.sources.clear();
    store.history.clear();
}

Source *storeFind(Store &store, const string &id) {
    for (size_t i = 0; i < store.sources.size(); i += 1) {
        if (store.sources[i].id == id) {
            return &store.sources[i];
        }
    }
    return nullptr;
}

bool storeHas(Store &store, const string &id) {
    return storeFind(store, id) != nullptr;
}

bool storeCreate(Store &store, const string &id, const string &category) {
    if (storeHas(store, id)) {
        return false;
    }
    if (static_cast<int>(store.sources.size()) >= MAX_SOURCES) {
        return false;
    }
    Source source;
    source.id = id;
    source.category = category;
    source.target = 0;
    source.total = 0;
    source.count = 0;
    store.sources.push_back(source);
    return true;
}

bool storeRemove(Store &store, const string &id) {
    for (size_t i = 0; i < store.sources.size(); i += 1) {
        if (store.sources[i].id == id) {
            store.sources.erase(store.sources.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

int storeSize(Store &store) {
    return static_cast<int>(store.sources.size());
}

void storePush(Store &store, const UndoRec &rec) {
    if (static_cast<int>(store.history.size()) >= MAX_HISTORY) {
        store.history.erase(store.history.begin());
    }
    store.history.push_back(rec);
}

bool storePop(Store &store, UndoRec &out) {
    if (store.history.empty()) {
        return false;
    }
    out = store.history.back();
    store.history.pop_back();
    return true;
}
