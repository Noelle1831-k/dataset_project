#include "app.h"

static int cmp_item_id(const void *pa, const void *pb) {
    const Item *a = *(const Item * const *)pa;
    const Item *b = *(const Item * const *)pb;
    return strcmp(a->id, b->id);
}

void store_init(Store *st) {
    st->size = 0;
}

int store_size(const Store *st) {
    return st->size;
}

Item *store_get(Store *st, const char *wid) {
    for (int i = 0; i < st->size; i += 1) {
        if (strcmp(st->items[i]->id, wid) == 0) {
            return st->items[i];
        }
    }
    return NULL;
}

bool store_has(const Store *st, const char *wid) {
    for (int i = 0; i < st->size; i += 1) {
        if (strcmp(st->items[i]->id, wid) == 0) {
            return true;
        }
    }
    return false;
}

bool store_put(Store *st, const Item *rec) {
    Item *existing = store_get(st, rec->id);
    if (existing != NULL) {
        *existing = *rec;
        return true;
    }
    if (st->size >= MAX_ITEMS) {
        return false;
    }
    Item *copy = (Item *)malloc(sizeof(Item));
    if (copy == NULL) {
        return false;
    }
    *copy = *rec;
    st->items[st->size] = copy;
    st->size += 1;
    return true;
}

bool store_remove(Store *st, const char *wid) {
    for (int i = 0; i < st->size; i += 1) {
        if (strcmp(st->items[i]->id, wid) == 0) {
            for (int j = i; j + 1 < st->size; j += 1) {
                st->items[j] = st->items[j + 1];
            }
            st->size -= 1;
            return true;
        }
    }
    return false;
}

int store_sorted(const Store *st, Item *out[], int max_out) {
    int n = st->size;
    if (n > max_out) {
        n = max_out;
    }
    for (int i = 0; i < n; i += 1) {
        out[i] = st->items[i];
    }
    qsort(out, (size_t)n, sizeof(Item *), cmp_item_id);
    return n;
}

int store_cultures(const Store *st) {
    int count = 0;
    for (int i = 0; i < st->size; i += 1) {
        bool seen = false;
        for (int j = 0; j < i; j += 1) {
            if (strcmp(st->items[i]->culture, st->items[j]->culture) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            count += 1;
        }
    }
    return count;
}
