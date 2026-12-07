#include "app.h"

void store_init(Store *st) {
    memset(st, 0, sizeof(Store));
}

int store_count(const Store *st) {
    return st->count;
}

int store_find(const Store *st, const char *sid) {
    for (int i = 0; i < st->count; i++) {
        if (strcmp(st->items[i].id, sid) == 0) {
            return i;
        }
    }
    return -1;
}

Item *store_get(Store *st, const char *sid) {
    int idx = store_find(st, sid);
    if (idx < 0) {
        return NULL;
    }
    return &st->items[idx];
}

bool store_full(const Store *st) {
    return st->count >= MAX_SNIPPETS;
}

void store_put(Store *st, const Item *item) {
    int idx = store_find(st, item->id);
    if (idx < 0) {
        if (st->count < MAX_SNIPPETS) {
            st->items[st->count] = *item;
            st->count++;
        }
    } else {
        st->items[idx] = *item;
    }
}

bool store_drop(Store *st, const char *sid) {
    int idx = store_find(st, sid);
    if (idx < 0) {
        return false;
    }
    for (int i = idx; i < st->count - 1; i++) {
        st->items[i] = st->items[i + 1];
    }
    st->count--;
    return true;
}

int store_list(Store *st, const char *tag, Item *out, int max_out) {
    int all = strcmp(tag, "*") == 0;
    int n = 0;
    for (int i = 0; i < st->count && n < max_out; i++) {
        if (all || strcmp(st->items[i].tag, tag) == 0) {
            out[n] = st->items[i];
            n++;
        }
    }
    return n;
}
