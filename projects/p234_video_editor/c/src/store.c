#include "app.h"

long long clip_end(const Clip *clip) {
    return clip->start + clip->duration;
}

int store_count(const Store *store) {
    return store->count;
}

int store_find_index(const Store *store, const char *id) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->clips[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

Clip *store_find(Store *store, const char *id) {
    int index = store_find_index(store, id);
    return index < 0 ? NULL : &store->clips[index];
}

const Clip *store_find_const(const Store *store, const char *id) {
    int index = store_find_index(store, id);
    return index < 0 ? NULL : &store->clips[index];
}

bool store_insert(Store *store, const Clip *clip) {
    if (store->count >= MAX_CLIPS) {
        return false;
    }
    store->clips[store->count] = *clip;
    store->count += 1;
    return true;
}

bool store_remove_at(Store *store, int index) {
    if (index < 0 || index >= store->count) {
        return false;
    }
    for (int cursor = index; cursor + 1 < store->count; cursor += 1) {
        store->clips[cursor] = store->clips[cursor + 1];
    }
    store->count -= 1;
    return true;
}
