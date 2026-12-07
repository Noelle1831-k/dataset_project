#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    store->target_ms = DEFAULT_TARGET_MS;
    store->max_clips = DEFAULT_MAX_CLIPS;
    store->min_score = DEFAULT_MIN_SCORE;
}

int store_count(const Store *store) {
    return store->count;
}

Clip *store_find(Store *store, const char *cid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->clips[i].id, cid) == 0) {
            return &store->clips[i];
        }
        i += 1;
    }
    return NULL;
}

const Clip *store_find_const(const Store *store, const char *cid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->clips[i].id, cid) == 0) {
            return &store->clips[i];
        }
        i += 1;
    }
    return NULL;
}

bool store_has(const Store *store, const char *cid) {
    if (store_find_const(store, cid) == NULL) {
        return false;
    }
    return true;
}

bool store_put(Store *store, const char *cid, int start, int end, int score) {
    Clip *slot;
    if (store->count >= STORE_CAPACITY) {
        return false;
    }
    slot = &store->clips[store->count];
    snprintf(slot->id, ID_BUF_LEN, "%s", cid);
    slot->start = start;
    slot->end = end;
    slot->score = score;
    store->count += 1;
    return true;
}

bool store_drop(Store *store, const char *cid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->clips[i].id, cid) == 0) {
            int j = i;
            while (j + 1 < store->count) {
                store->clips[j] = store->clips[j + 1];
                j += 1;
            }
            store->count -= 1;
            return true;
        }
        i += 1;
    }
    return false;
}

void store_set_config(Store *store, int target_ms, int max_clips, int min_score) {
    store->target_ms = target_ms;
    store->max_clips = max_clips;
    store->min_score = min_score;
}

Store *store_snapshot(const Store *store) {
    Store *copy = (Store *)malloc(sizeof(Store));
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, store, sizeof(Store));
    return copy;
}

void store_restore(Store *store, const Store *snap) {
    if (snap == NULL) {
        return;
    }
    memcpy(store, snap, sizeof(Store));
}
