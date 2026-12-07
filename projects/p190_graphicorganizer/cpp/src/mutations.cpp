#include "app.hpp"

std::string addElement(Store &store, History &history, const Item &item) {
    if (store.has(item.id)) {
        return "EXISTS";
    }
    store.put(item);
    history.recordAdd(item.id);
    return "";
}

std::string updateElement(Store &store, History &history, const Item &item) {
    const Item *old = store.get(item.id);
    if (old == nullptr) {
        return "NOT_FOUND";
    }
    history.recordUpdate(*old);
    store.put(item);
    return "";
}

std::string deleteElement(Store &store, History &history, const std::string &ident) {
    const Item *old = store.get(ident);
    if (old == nullptr) {
        return "NOT_FOUND";
    }
    history.recordDelete(*old);
    store.remove(ident);
    return "";
}
