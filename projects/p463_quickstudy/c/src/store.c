#include "app.h"

Store g_store = {NULL, 0, 0};

static bool store_reserve(size_t needed) {
    if (needed <= g_store.capacity) {
        return true;
    }
    size_t next = g_store.capacity == 0 ? 8 : g_store.capacity * 2;
    while (next < needed) {
        next *= 2;
    }
    Item *items = (Item *)realloc(g_store.items, next * sizeof(Item));
    if (items == NULL) {
        return false;
    }
    g_store.items = items;
    g_store.capacity = next;
    return true;
}

void store_reset(void) {
    g_store.count = 0;
}

int store_count(void) {
    return (int)g_store.count;
}

int store_find_index(const char *item_id) {
    for (size_t index = 0; index < g_store.count; index += 1) {
        if (strcmp(g_store.items[index].id, item_id) == 0) {
            return (int)index;
        }
    }
    return -1;
}

Item *store_get(const char *item_id) {
    int index = store_find_index(item_id);
    if (index < 0) {
        return NULL;
    }
    return &g_store.items[index];
}

bool store_insert(const Item *record) {
    if (g_store.count >= MAX_ITEMS) {
        return false;
    }
    if (!store_reserve(g_store.count + 1)) {
        return false;
    }
    g_store.items[g_store.count] = *record;
    g_store.count += 1;
    return true;
}

bool store_remove_at(int index) {
    if (index < 0 || index >= store_count()) {
        return false;
    }
    size_t position = (size_t)index;
    for (size_t cursor = position; cursor + 1 < g_store.count; cursor += 1) {
        g_store.items[cursor] = g_store.items[cursor + 1];
    }
    g_store.count -= 1;
    return true;
}

void store_replace_all(const Item *records, size_t count) {
    if (!store_reserve(count)) {
        return;
    }
    for (size_t index = 0; index < count; index += 1) {
        g_store.items[index] = records[index];
    }
    g_store.count = count;
}

Item *store_export(size_t *count) {
    size_t amount = g_store.count;
    *count = amount;
    if (amount == 0) {
        return NULL;
    }
    Item *copy = (Item *)malloc(amount * sizeof(Item));
    if (copy == NULL) {
        *count = 0;
        return NULL;
    }
    for (size_t index = 0; index < amount; index += 1) {
        copy[index] = g_store.items[index];
    }
    return copy;
}
