#include "app.hpp"

std::vector<Item> filterLayer(const std::vector<Item> &items, long long layer) {
    if (layer < 0) {
        return items;
    }
    std::vector<Item> selected;
    std::size_t index = 0;
    while (index < items.size()) {
        if (items[index].layer == layer) {
            selected.push_back(items[index]);
        }
        index += 1;
    }
    return selected;
}

std::vector<Item> listItems(const Store &store, long long layer) {
    return filterLayer(store.ordered(), layer);
}

long long countLayer(const Store &store, long long layer) {
    long long total = 0;
    for (std::map<std::string, Item>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        if (it->second.layer == layer) {
            total += 1;
        }
    }
    return total;
}

bool containsLabel(const Store &store, const std::string &label) {
    for (std::map<std::string, Item>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        if (it->second.label == label) {
            return true;
        }
    }
    return false;
}
