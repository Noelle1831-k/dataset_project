#include "app.hpp"

#include <algorithm>

using namespace std;

static const int MAX_ITEMS = 10000;

int find_index(const Store &store, int ident) {
    int low = 0;
    int high = static_cast<int>(store.items.size()) - 1;
    while (low <= high) {
        int middle = (low + high) / 2;
        int current = store.items[middle].id;
        if (current == ident) {
            return middle;
        }
        if (current < ident) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return -1;
}

Entity *find_entity(Store &store, int ident) {
    int index = find_index(store, ident);
    if (index < 0) {
        return nullptr;
    }
    return &store.items[index];
}

Entity *add_entity(Store &store, const string &kind, const string &habitat,
                   int rarity, int count, const string &name) {
    if (static_cast<int>(store.items.size()) >= MAX_ITEMS) {
        return nullptr;
    }
    Entity entity;
    entity.id = store.next_id;
    entity.kind = kind;
    entity.habitat = habitat;
    entity.rarity = rarity;
    entity.count = count;
    entity.name = name;
    store.next_id += 1;
    store.items.push_back(entity);
    return &store.items.back();
}

bool remove_index(Store &store, int index, Entity &removed) {
    if (index < 0 || index >= static_cast<int>(store.items.size())) {
        return false;
    }
    removed = store.items[index];
    store.items.erase(store.items.begin() + index);
    return true;
}

void insert_index(Store &store, int index, const Entity &entity) {
    int size = static_cast<int>(store.items.size());
    if (index < 0) {
        index = 0;
    }
    if (index > size) {
        index = size;
    }
    store.items.insert(store.items.begin() + index, entity);
    if (store.next_id <= entity.id) {
        store.next_id = entity.id + 1;
    }
}

void replace_index(Store &store, int index, const Entity &entity) {
    if (index >= 0 && index < static_cast<int>(store.items.size())) {
        store.items[index] = entity;
    }
}
