#include "app.h"

static int cmp_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void store_init(Store *store) {
    store->count = 0;
}

int store_find(const Store *store, int id) {
    int i = 0;
    for (i = 0; i < store->count; i += 1) {
        if (store->items[i].id == id) {
            return i;
        }
    }
    return -1;
}

Record *store_get(Store *store, int id) {
    int at = store_find(store, id);
    if (at < 0) {
        return NULL;
    }
    return &store->items[at];
}

int store_has(const Store *store, int id) {
    return store_find(store, id) >= 0;
}

int store_is_full(const Store *store) {
    if (store->count >= MAX_RECORDS) {
        return 1;
    }
    return 0;
}

void store_put(Store *store, const Record *rec) {
    int at = store_find(store, rec->id);
    if (at >= 0) {
        store->items[at] = *rec;
        return;
    }
    if (store->count >= MAX_RECORDS) {
        return;
    }
    store->items[store->count] = *rec;
    store->count += 1;
}

int store_drop(Store *store, int id, Record *out) {
    int at = store_find(store, id);
    int i = 0;
    if (at < 0) {
        return 0;
    }
    *out = store->items[at];
    for (i = at; i + 1 < store->count; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->count -= 1;
    return 1;
}

int store_ids(const Store *store, int *out) {
    int i = 0;
    for (i = 0; i < store->count; i += 1) {
        out[i] = store->items[i].id;
    }
    qsort(out, (size_t)store->count, sizeof(int), cmp_int);
    return store->count;
}

int store_filter_ids(const Store *store, const char *project, const char *sev,
                     const char *status, const char *tag, int *out) {
    int i = 0;
    int total = 0;
    int found = 0;
    Record *rec = NULL;
    total = store_ids(store, out);
    for (i = 0; i < total; i += 1) {
        rec = store_get((Store *)store, out[i]);
        if (strcmp(project, "*") != 0 && strcmp(rec->project, project) != 0) {
            continue;
        }
        if (strcmp(sev, "*") != 0 && strcmp(rec->sev, sev) != 0) {
            continue;
        }
        if (strcmp(status, "*") != 0 && strcmp(rec->status, status) != 0) {
            continue;
        }
        if (strcmp(tag, "*") != 0) {
            int j = 0;
            int has = 0;
            for (j = 0; j < rec->ntags; j += 1) {
                if (strcmp(rec->tags[j], tag) == 0) {
                    has = 1;
                    break;
                }
            }
            if (!has) {
                continue;
            }
        }
        out[found] = out[i];
        found += 1;
    }
    return found;
}
