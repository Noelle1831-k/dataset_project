#include "app.h"

int compare_ids(const char *left, const char *right) {
    return strcmp(left, right);
}

void store_init(Store *store) {
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

int store_exists(const Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].id, id) == 0) {
            return 1;
        }
    }
    return 0;
}

Profile *store_find(Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].id, id) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

const Profile *store_find_const(const Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].id, id) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

void store_put(Store *store, const Profile *profile) {
    Profile *existing = store_find(store, profile->id);
    if (existing != NULL) {
        *existing = *profile;
        return;
    }
    if (store->count < MAX_PROFILES) {
        store->items[store->count] = *profile;
        store->count += 1;
    }
}

int store_remove(Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].id, id) == 0) {
            if (i + 1 < store->count) {
                memmove(&store->items[i], &store->items[i + 1],
                        (size_t)(store->count - i - 1) * sizeof(Profile));
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

void store_snapshot(const Store *store, Store *snapshot) {
    *snapshot = *store;
}

void store_restore(Store *store, const Store *snapshot) {
    *store = *snapshot;
}

static int compare_profile_ptrs(const void *left, const void *right) {
    const Profile *a = *(const Profile * const *)left;
    const Profile *b = *(const Profile * const *)right;
    return strcmp(a->id, b->id);
}

int store_sorted(const Store *store, const Profile **out, int cap) {
    int count = store->count;
    if (count > cap) {
        count = cap;
    }
    for (int i = 0; i < count; i += 1) {
        out[i] = &store->items[i];
    }
    qsort((void *)out, (size_t)count, sizeof(const Profile *), compare_profile_ptrs);
    return count;
}
