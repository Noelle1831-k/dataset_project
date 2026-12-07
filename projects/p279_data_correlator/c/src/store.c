#include "app.h"

static Store g_store;

Store *store_instance(void) {
    g_store.count = 0;
    return &g_store;
}

Dataset *store_find(Store *st, const char *id) {
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->items[i].id, id) == 0) {
            return &st->items[i];
        }
    }
    return NULL;
}

int store_create(Store *st, const char *id, const char *name) {
    if (st->count >= MAX_DATASETS) {
        return 0;
    }
    Dataset *d = &st->items[st->count];
    strncpy(d->id, id, MAX_NAME);
    d->id[MAX_NAME] = '\0';
    strncpy(d->name, name, MAX_NAME);
    d->name[MAX_NAME] = '\0';
    d->n = 0;
    st->count += 1;
    return 1;
}

void store_drop(Store *st, const char *id) {
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->items[i].id, id) == 0) {
            for (int j = i; j + 1 < st->count; j += 1) {
                st->items[j] = st->items[j + 1];
            }
            st->count -= 1;
            return;
        }
    }
}

static int cmp_id(const void *left, const void *right) {
    const char *a = *(const char *const *)left;
    const char *b = *(const char *const *)right;
    return strcmp(a, b);
}

int store_sorted_ids(Store *st, char *out[], int max) {
    int count = 0;
    for (int i = 0; i < st->count && count < max; i += 1) {
        out[count] = st->items[i].id;
        count += 1;
    }
    if (count > 1) {
        qsort(out, (size_t)count, sizeof(char *), cmp_id);
    }
    return count;
}
