#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    for (int i = 0; i < MAX_VERBS; i += 1) {
        store->items[i].vid[0] = '\0';
    }
}

int store_has(const Store *store, const char *vid) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].vid, vid) == 0) {
            return 1;
        }
    }
    return 0;
}

Verb *store_find(Store *store, const char *vid) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].vid, vid) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

void store_put(Store *store, const Verb *verb) {
    Verb *slot = store_find(store, verb->vid);
    if (slot != NULL) {
        *slot = *verb;
        return;
    }
    if (store->count >= MAX_VERBS) {
        return;
    }
    store->items[store->count] = *verb;
    store->count += 1;
}

int store_remove(Store *store, const char *vid) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].vid, vid) == 0) {
            for (int j = i; j < store->count - 1; j += 1) {
                store->items[j] = store->items[j + 1];
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

int store_size(const Store *store) {
    return store->count;
}

int store_order(const Store *store, int *out) {
    int n = store->count;
    for (int i = 0; i < n; i += 1) {
        out[i] = i;
    }
    for (int i = 1; i < n; i += 1) {
        int pick = out[i];
        int j = i - 1;
        while (j >= 0 && strcmp(store->items[out[j]].vid,
                                store->items[pick].vid) > 0) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = pick;
    }
    return n;
}

int scan_by_lang(const Store *store, const char *lang, int *out) {
    int n = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].lang, lang) == 0) {
            out[n] = i;
            n += 1;
        }
    }
    return n;
}
