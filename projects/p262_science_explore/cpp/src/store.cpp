#include "app.hpp"

Item *find_item(Store &store, const std::string &ident) {
    for (size_t i = 0; i < store.items.size(); ++i) {
        if (store.items[i].id == ident) {
            return &store.items[i];
        }
    }
    return nullptr;
}

bool add_item(Store &store, const Item &item) {
    if (find_item(store, item.id) != nullptr) {
        return false;
    }
    Item fresh = item;
    store.items.push_back(fresh);
    return true;
}

bool remove_item(Store &store, const std::string &ident) {
    for (size_t i = 0; i < store.items.size(); ++i) {
        if (store.items[i].id == ident) {
            store.items.erase(store.items.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}
