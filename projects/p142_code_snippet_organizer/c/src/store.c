#include "app.h"

int store_insert(Store *store, const Snippet *item) {
    if (store->count >= store->capacity) {
        int next = store->capacity > 0 ? store->capacity * 2 : 16;
        Snippet *grown = (Snippet *)realloc(store->items,
            (size_t)next * sizeof(Snippet));
        if (grown == NULL) {
            return 0;
        }
        store->items = grown;
        store->capacity = next;
    }
    store->items[store->count] = *item;
    store->count += 1;
    return 1;
}

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

void store_free(Store *store) {
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

Snippet *store_find(Store *store, const char *sid) {
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(store->items[i].sid, sid) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

int store_remove(Store *store, const char *sid) {
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(store->items[i].sid, sid) == 0) {
            if (i + 1 < store->count) {
                memmove(&store->items[i], &store->items[i + 1],
                    (size_t)(store->count - i - 1) * sizeof(Snippet));
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

Snippet *store_snapshot(const Store *store, int *count) {
    int amount = store->count > 0 ? store->count : 1;
    Snippet *copy = (Snippet *)malloc((size_t)amount * sizeof(Snippet));
    if (copy == NULL) {
        *count = 0;
        return NULL;
    }
    for (int i = 0; i < store->count; ++i) {
        copy[i] = store->items[i];
    }
    *count = store->count;
    return copy;
}

void store_restore(Store *store, Snippet *items, int count) {
    free(store->items);
    store->items = items;
    store->count = count;
    store->capacity = count;
}

int store_unique_languages(const Store *store) {
    int unique = 0;
    for (int i = 0; i < store->count; ++i) {
        int seen = 0;
        for (int j = 0; j < i; ++j) {
            if (strcmp(store->items[j].lang, store->items[i].lang) == 0) {
                seen = 1;
                break;
            }
        }
        if (!seen) {
            unique += 1;
        }
    }
    return unique;
}

int store_unique_tags(const Store *store) {
    int unique = 0;
    for (int i = 0; i < store->count; ++i) {
        for (int a = 0; a < store->items[i].tag_count; ++a) {
            int seen = 0;
            for (int j = 0; j <= i; ++j) {
                int upto = j < i ? store->items[j].tag_count : a;
                for (int b = 0; b < upto; ++b) {
                    if (strcmp(store->items[j].tags[b],
                            store->items[i].tags[a]) == 0) {
                        seen = 1;
                        break;
                    }
                }
                if (seen) {
                    break;
                }
            }
            if (!seen) {
                unique += 1;
            }
        }
    }
    return unique;
}
