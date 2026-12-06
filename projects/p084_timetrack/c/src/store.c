#include "app.h"

static int cmp_id(const void *pa, const void *pb) {
    const Entry *left = (const Entry *)pa;
    const Entry *right = (const Entry *)pb;
    return strcmp(left->entry_id, right->entry_id);
}

void store_init(Store *store) {
    store->count = 0;
}

Entry *store_find(Store *store, const char *entry_id) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index].entry_id, entry_id) == 0) {
            return &store->items[index];
        }
    }
    return NULL;
}

int store_contains(Store *store, const char *entry_id) {
    return store_find(store, entry_id) != NULL;
}

int store_count(Store *store) {
    return store->count;
}

int store_put(Store *store, const char *entry_id, const char *category, int minutes) {
    Entry *current = store_find(store, entry_id);
    if (current != NULL) {
        copy_text(current->category, category, MAX_TOKEN);
        current->minutes = minutes;
        return 1;
    }
    if (store->count >= MAX_ENTRIES) {
        return 0;
    }
    Entry *slot = &store->items[store->count];
    copy_text(slot->entry_id, entry_id, MAX_TOKEN);
    copy_text(slot->category, category, MAX_TOKEN);
    slot->minutes = minutes;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, const char *entry_id) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index].entry_id, entry_id) != 0) {
            continue;
        }
        for (int move = index; move + 1 < store->count; move += 1) {
            store->items[move] = store->items[move + 1];
        }
        store->count -= 1;
        return 1;
    }
    return 0;
}

int store_entries_by_id(Store *store, Entry *out) {
    int count = store->count;
    if (count > 0) {
        memcpy(out, store->items, sizeof(Entry) * (size_t)count);
    }
    qsort(out, (size_t)count, sizeof(Entry), cmp_id);
    return count;
}

int store_distinct_categories(Store *store) {
    int distinct = 0;
    for (int index = 0; index < store->count; index += 1) {
        int seen = 0;
        for (int probe = 0; probe < index; probe += 1) {
            if (strcmp(store->items[probe].category, store->items[index].category) == 0) {
                seen = 1;
                break;
            }
        }
        if (!seen) {
            distinct += 1;
        }
    }
    return distinct;
}

int store_total_minutes(Store *store) {
    int total = 0;
    for (int index = 0; index < store->count; index += 1) {
        total += store->items[index].minutes;
    }
    return total;
}
