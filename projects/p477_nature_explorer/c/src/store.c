#include "app.h"

void store_init(Store *store) {
    store->size = 0;
    store->next_id = 1;
    memset(store->items, 0, sizeof(store->items));
}

int store_find_index(const Store *store, int ident) {
    int low = 0;
    int high = store->size - 1;
    while (low <= high) {
        int middle = (low + high) / 2;
        int current = store->items[middle].id;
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

Entity *store_add(Store *store, const char *kind, const char *habitat,
                  int rarity, int count, const char *name) {
    if (store->size >= MAX_ITEMS) {
        return NULL;
    }
    Entity *entity = &store->items[store->size];
    memset(entity, 0, sizeof(Entity));
    entity->id = store->next_id;
    copy_text(entity->kind, sizeof(entity->kind), kind);
    copy_text(entity->habitat, sizeof(entity->habitat), habitat);
    entity->rarity = rarity;
    entity->count = count;
    copy_text(entity->name, sizeof(entity->name), name);
    store->next_id += 1;
    store->size += 1;
    return entity;
}

bool store_remove(Store *store, int index, Entity *removed) {
    if (index < 0 || index >= store->size) {
        return false;
    }
    *removed = store->items[index];
    for (int i = index; i + 1 < store->size; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->size -= 1;
    return true;
}

void store_insert(Store *store, int index, const Entity *entity) {
    if (index < 0) {
        index = 0;
    }
    if (index > store->size) {
        index = store->size;
    }
    for (int i = store->size; i > index; i -= 1) {
        store->items[i] = store->items[i - 1];
    }
    store->items[index] = *entity;
    store->size += 1;
    if (store->next_id <= entity->id) {
        store->next_id = entity->id + 1;
    }
}

void store_replace(Store *store, int index, const Entity *entity) {
    if (index >= 0 && index < store->size) {
        store->items[index] = *entity;
    }
}
