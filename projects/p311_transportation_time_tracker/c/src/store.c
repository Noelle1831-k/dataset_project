#include "app.h"

void store_init(Store *st) {
    st->count = 0;
}

int store_count(const Store *st) {
    return st->count;
}

Record *store_get(Store *st, const char *rid) {
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->items[i].id, rid) == 0) {
            return &st->items[i];
        }
    }
    return NULL;
}

bool store_has(const Store *st, const char *rid) {
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->items[i].id, rid) == 0) {
            return true;
        }
    }
    return false;
}

bool store_insert(Store *st, const Record *rec) {
    if (st->count >= MAX_RECORDS) {
        return false;
    }
    st->items[st->count] = *rec;
    st->count += 1;
    return true;
}

bool store_replace(Store *st, const Record *rec) {
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->items[i].id, rec->id) == 0) {
            st->items[i] = *rec;
            return true;
        }
    }
    return store_insert(st, rec);
}

bool store_remove(Store *st, const char *rid) {
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->items[i].id, rid) == 0) {
            for (int j = i; j + 1 < st->count; j += 1) {
                st->items[j] = st->items[j + 1];
            }
            st->count -= 1;
            return true;
        }
    }
    return false;
}

static int compare_id(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    return strcmp(a->id, b->id);
}

int store_all(const Store *st, Record *out) {
    int n = st->count;
    for (int i = 0; i < n; i += 1) {
        out[i] = st->items[i];
    }
    qsort(out, (size_t)n, sizeof(Record), compare_id);
    return n;
}
