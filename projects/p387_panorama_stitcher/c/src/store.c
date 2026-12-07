#include "app.h"

Frame *store_find(Store *store, const char *fid) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->frames[index].fid, fid) == 0) {
            return &store->frames[index];
        }
        index++;
    }
    return NULL;
}

bool store_insert(Store *store, const Frame *frame) {
    if (store_find(store, frame->fid) != NULL) {
        return false;
    }
    if (store->count >= CAPACITY) {
        return false;
    }
    store->frames[store->count] = *frame;
    store->count++;
    return true;
}

bool store_erase(Store *store, const char *fid) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->frames[index].fid, fid) == 0) {
            int pos = index;
            while (pos + 1 < store->count) {
                store->frames[pos] = store->frames[pos + 1];
                pos++;
            }
            store->count--;
            return true;
        }
        index++;
    }
    return false;
}

int store_count(const Store *store) {
    return store->count;
}

int store_span_width(const Store *store) {
    if (store->count == 0) {
        return 0;
    }
    int low = store->frames[0].x;
    int high = store->frames[0].x + store->frames[0].w;
    int index = 1;
    while (index < store->count) {
        const Frame *frame = &store->frames[index];
        int left = frame->x;
        int right = frame->x + frame->w;
        if (left < low) {
            low = left;
        }
        if (right > high) {
            high = right;
        }
        index++;
    }
    return high - low;
}
