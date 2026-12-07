#include "app.hpp"

Store g_store;

void store_reset() {
    g_store.items.clear();
}

int store_size() {
    return static_cast<int>(g_store.items.size());
}

int store_find_index(const std::string &item_id) {
    for (int index = 0; index < store_size(); ++index) {
        if (g_store.items[static_cast<std::size_t>(index)].id == item_id) {
            return index;
        }
    }
    return -1;
}

Item *store_get(const std::string &item_id) {
    int index = store_find_index(item_id);
    if (index < 0) {
        return nullptr;
    }
    return &g_store.items[static_cast<std::size_t>(index)];
}

bool store_insert(const Item &record) {
    if (store_size() >= MAX_ITEMS) {
        return false;
    }
    g_store.items.push_back(record);
    return true;
}

bool store_remove_at(int index) {
    if (index < 0 || index >= store_size()) {
        return false;
    }
    g_store.items.erase(g_store.items.begin() + index);
    return true;
}

void store_replace_all(const std::vector<Item> &records) {
    g_store.items.clear();
    for (std::size_t index = 0; index < records.size(); ++index) {
        g_store.items.push_back(records[index]);
    }
}

std::vector<Item> store_clone_items() {
    std::vector<Item> copied;
    for (std::size_t index = 0; index < g_store.items.size(); ++index) {
        copied.push_back(g_store.items[index]);
    }
    return copied;
}
