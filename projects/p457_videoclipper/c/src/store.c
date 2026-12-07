#include "app.h"

static int compare_clip_ids(const void *left_ptr, const void *right_ptr) {
    Clip *left = *((Clip * const *)left_ptr);
    Clip *right = *((Clip * const *)right_ptr);
    return strcmp(left->id, right->id);
}

Clip *find_clip(Store *store, const char *clip_id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->clips[index].id, clip_id) == 0) {
            return &store->clips[index];
        }
        index += 1;
    }
    return NULL;
}

int has_clip(Store *store, const char *clip_id) {
    return find_clip(store, clip_id) != NULL;
}

void put_clip(Store *store, const Clip *clip) {
    Clip *existing = find_clip(store, clip->id);
    if (existing != NULL) {
        *existing = *clip;
        return;
    }
    if (store->count < MAX_CLIPS) {
        store->clips[store->count] = *clip;
        store->count += 1;
    }
}

int remove_clip(Store *store, const char *clip_id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->clips[index].id, clip_id) == 0) {
            int move = index;
            while (move + 1 < store->count) {
                store->clips[move] = store->clips[move + 1];
                move += 1;
            }
            store->count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

int clips_in_id_order(Store *store, Clip **out, int capacity) {
    int count = store->count;
    if (count > capacity) {
        count = capacity;
    }
    int index = 0;
    while (index < count) {
        out[index] = &store->clips[index];
        index += 1;
    }
    qsort(out, (size_t)count, sizeof(Clip *), compare_clip_ids);
    return count;
}

int live_durations(Store *store, long long *out, int capacity) {
    int count = store->count;
    if (count > capacity) {
        count = capacity;
    }
    int index = 0;
    while (index < count) {
        out[index] = store->clips[index].end - store->clips[index].start;
        index += 1;
    }
    return count;
}
