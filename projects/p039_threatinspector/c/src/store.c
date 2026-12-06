#include "app.h"

void store_init(Store *st) {
    st->count = 0;
}

int store_find(const Store *st, const char *fid) {
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->items[i].fid, fid) == 0) {
            return i;
        }
    }
    return -1;
}

bool store_has(const Store *st, const char *fid) {
    return store_find(st, fid) >= 0;
}

Rec *store_at(Store *st, int idx) {
    if (idx < 0 || idx >= st->count) {
        return NULL;
    }
    return &st->items[idx];
}

int store_insert(Store *st, const Rec *rec) {
    if (st->count >= STORE_CAPACITY) {
        return -1;
    }
    st->items[st->count] = *rec;
    st->count += 1;
    return st->count - 1;
}

bool store_erase(Store *st, const char *fid) {
    int idx = store_find(st, fid);
    if (idx < 0) {
        return false;
    }
    for (int i = idx; i + 1 < st->count; i += 1) {
        st->items[i] = st->items[i + 1];
    }
    st->count -= 1;
    return true;
}

int store_count(const Store *st) {
    return st->count;
}

bool store_at_capacity(const Store *st) {
    return st->count >= STORE_CAPACITY;
}

int store_copy(const Store *st, Rec *out) {
    for (int i = 0; i < st->count; i += 1) {
        out[i] = st->items[i];
    }
    return st->count;
}

void record_init(Rec *rec, const char *fid, const char *name, int score,
                 int size, const char *cls, int flags) {
    strcpy(rec->fid, fid);
    strcpy(rec->name, name);
    strcpy(rec->cls, cls);
    rec->score = score;
    rec->size = size;
    rec->flags = flags;
    rec->quarantined = false;
}
