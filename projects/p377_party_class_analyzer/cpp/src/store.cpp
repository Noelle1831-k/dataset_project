#include "app.hpp"

static const int MAX_CLASSES = 64;

Store::Store() : cap(4) {
    classes.reserve(MAX_CLASSES);
    party.reserve(12);
}

void Store::reset(int new_cap) {
    cap = new_cap;
    classes.clear();
    party.clear();
}

ClassItem *store_find(Store &store, const std::string &cid) {
    for (std::size_t index = 0; index < store.classes.size(); index += 1) {
        if (store.classes[index].cid == cid) {
            return &store.classes[index];
        }
    }
    return nullptr;
}

int store_party_index(Store &store, const std::string &cid) {
    for (std::size_t index = 0; index < store.party.size(); index += 1) {
        if (store.party[index] == cid) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

bool store_add_class(Store &store, const ClassItem &item) {
    if (static_cast<int>(store.classes.size()) >= MAX_CLASSES) {
        return false;
    }
    store.classes.push_back(item);
    return true;
}

bool store_insert_party(Store &store, const std::string &cid, int index) {
    if (static_cast<int>(store.party.size()) >= store.cap) {
        return false;
    }
    int position = index;
    if (position < 0 || position > static_cast<int>(store.party.size())) {
        position = static_cast<int>(store.party.size());
    }
    store.party.insert(store.party.begin() + position, cid);
    return true;
}
