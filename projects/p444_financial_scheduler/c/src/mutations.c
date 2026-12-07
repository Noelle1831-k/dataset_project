#include "app.h"

static char *dup_text(const char *text) {
    size_t size = strlen(text) + 1;
    char *out = (char *)malloc(size);
    if (out != NULL) {
        memcpy(out, text, size);
    }
    return out;
}

int add_entry(Store *store, const char *id, const char *kind, int amount, int day, const char *category, Record *record) {
    if (store_find(store, id) >= 0) {
        return RC_DUP;
    }
    if (store->count >= store->capacity) {
        return RC_CAPACITY;
    }
    Entry entry;
    entry_init(&entry, id, kind, amount, day, category);
    store_append_move(store, &entry);
    record->op = OP_ADD;
    record->id = dup_text(id);
    record->has_prev = 0;
    return RC_OK;
}

int update_entry(Store *store, const char *id, int amount, int day, const char *category, Record *record) {
    int index = store_find(store, id);
    if (index < 0) {
        return RC_NOTFOUND;
    }
    Entry *old = &store->rows[index];
    entry_clone(&record->prev, old);
    record->op = OP_UPDATE;
    record->id = dup_text(id);
    record->has_prev = 1;
    old->amount = amount;
    old->day = day;
    free(old->category);
    old->category = dup_text(category);
    return RC_OK;
}

int delete_entry(Store *store, const char *id, Record *record) {
    int index = store_find(store, id);
    if (index < 0) {
        return RC_NOTFOUND;
    }
    store_remove(store, index, &record->prev);
    record->op = OP_DELETE;
    record->id = dup_text(id);
    record->has_prev = 1;
    return RC_OK;
}
