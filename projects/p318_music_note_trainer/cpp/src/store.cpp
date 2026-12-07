#include "app.hpp"

#include <vector>

using namespace std;

bool storeAdd(Store &store, const Exercise &item) {
    if (storeGet(store, item.id) != nullptr) {
        return false;
    }
    store.items.push_back(item);
    return true;
}

Exercise *storeGet(Store &store, int id) {
    for (size_t index = 0; index < store.items.size(); ++index) {
        if (store.items[index].id == id) {
            return &store.items[index];
        }
    }
    return nullptr;
}

bool storeRemove(Store &store, int id) {
    for (size_t index = 0; index < store.items.size(); ++index) {
        if (store.items[index].id == id) {
            store.items.erase(store.items.begin() + static_cast<int>(index));
            return true;
        }
    }
    return false;
}

int storeSize(const Store &store) {
    return static_cast<int>(store.items.size());
}
