#include "app.h"

static char *copy_text(const char *text) {
    size_t size = strlen(text) + 1;
    char *out = (char *)malloc(size);
    if (out != NULL) {
        memcpy(out, text, size);
    }
    return out;
}

void entry_init(Entry *entry, const char *id, const char *kind, int amount, int day, const char *category) {
    entry->id = copy_text(id);
    entry->kind = copy_text(kind);
    entry->amount = amount;
    entry->day = day;
    entry->category = copy_text(category);
}

void entry_clone(Entry *dst, const Entry *src) {
    entry_init(dst, src->id, src->kind, src->amount, src->day, src->category);
}

void entry_free(Entry *entry) {
    free(entry->id);
    free(entry->kind);
    free(entry->category);
    entry->id = NULL;
    entry->kind = NULL;
    entry->category = NULL;
}

void store_init(Store *store) {
    store->capacity = STORE_CAPACITY;
    store->count = 0;
    store->rows = (Entry *)malloc(sizeof(Entry) * (size_t)store->capacity);
}

void store_free(Store *store) {
    for (int index = 0; index < store->count; ++index) {
        entry_free(&store->rows[index]);
    }
    free(store->rows);
    store->rows = NULL;
    store->count = 0;
}

int store_find(const Store *store, const char *id) {
    for (int index = 0; index < store->count; ++index) {
        if (strcmp(store->rows[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

void store_append_move(Store *store, Entry *entry) {
    if (store->count < store->capacity) {
        store->rows[store->count] = *entry;
        store->count += 1;
        entry->id = NULL;
        entry->kind = NULL;
        entry->category = NULL;
    }
}

void store_put_clone(Store *store, const Entry *entry) {
    int index = store_find(store, entry->id);
    if (index >= 0) {
        entry_free(&store->rows[index]);
        entry_clone(&store->rows[index], entry);
    } else if (store->count < store->capacity) {
        entry_clone(&store->rows[store->count], entry);
        store->count += 1;
    }
}

void store_remove(Store *store, int index, Entry *out) {
    *out = store->rows[index];
    for (int pos = index; pos + 1 < store->count; ++pos) {
        store->rows[pos] = store->rows[pos + 1];
    }
    store->count -= 1;
}
