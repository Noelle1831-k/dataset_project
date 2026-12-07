#include "app.h"

static bool vec_reserve(RecordVec *vec, size_t needed) {
    if (vec->cap >= needed) {
        return true;
    }
    size_t next = vec->cap == 0 ? 8 : vec->cap * 2;
    while (next < needed) {
        next *= 2;
    }
    Record *items = realloc(vec->items, next * sizeof(Record));
    if (items == NULL) {
        return false;
    }
    vec->items = items;
    vec->cap = next;
    return true;
}

static bool vec_push(RecordVec *vec, const Record *record) {
    if (!vec_reserve(vec, vec->len + 1)) {
        return false;
    }
    vec->items[vec->len] = *record;
    vec->len += 1;
    return true;
}

static int compare_id(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    return (a->id > b->id) - (a->id < b->id);
}

void store_init(Store *store) {
    store->records.items = NULL;
    store->records.len = 0;
    store->records.cap = 0;
}

void store_free(Store *store) {
    free(store->records.items);
    store->records.items = NULL;
    store->records.len = 0;
    store->records.cap = 0;
}

Record *store_find(Store *store, int id) {
    size_t index = 0;
    while (index < store->records.len) {
        if (store->records.items[index].id == id) {
            return &store->records.items[index];
        }
        index += 1;
    }
    return NULL;
}

bool store_add(Store *store, const Record *record) {
    Record *existing = store_find(store, record->id);
    if (existing != NULL) {
        *existing = *record;
        return true;
    }
    return vec_push(&store->records, record);
}

bool store_remove(Store *store, int id) {
    size_t index = 0;
    while (index < store->records.len) {
        if (store->records.items[index].id == id) {
            size_t move = index;
            while (move + 1 < store->records.len) {
                store->records.items[move] = store->records.items[move + 1];
                move += 1;
            }
            store->records.len -= 1;
            return true;
        }
        index += 1;
    }
    return false;
}

void store_collect(const Store *store, RecordVec *out) {
    out->items = NULL;
    out->len = 0;
    out->cap = 0;
    size_t index = 0;
    while (index < store->records.len) {
        vec_push(out, &store->records.items[index]);
        index += 1;
    }
    if (out->len > 1) {
        qsort(out->items, out->len, sizeof(Record), compare_id);
    }
}

void store_snapshot(const Store *store, RecordVec *out) {
    out->items = NULL;
    out->len = 0;
    out->cap = 0;
    size_t index = 0;
    while (index < store->records.len) {
        vec_push(out, &store->records.items[index]);
        index += 1;
    }
}

void store_restore(Store *store, const RecordVec *snapshot) {
    free(store->records.items);
    store->records.items = NULL;
    store->records.len = 0;
    store->records.cap = 0;
    if (vec_reserve(&store->records, snapshot->len)) {
        size_t index = 0;
        while (index < snapshot->len) {
            store->records.items[index] = snapshot->items[index];
            index += 1;
        }
        store->records.len = snapshot->len;
    }
}
