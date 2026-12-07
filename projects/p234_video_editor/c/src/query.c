#include "app.h"

bool clip_intersects(const Clip *clip, long long low, long long high) {
    return clip->start <= high && clip_end(clip) >= low;
}

static int compare_clips(const void *left, const void *right) {
    const Clip *a = (const Clip *)left;
    const Clip *b = (const Clip *)right;
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int query_collect(const Store *store, long long low, long long high, Clip *selected) {
    int count = 0;
    for (int index = 0; index < store->count; index += 1) {
        if (clip_intersects(&store->clips[index], low, high)) {
            selected[count] = store->clips[index];
            count += 1;
        }
    }
    qsort(selected, (size_t)count, sizeof(Clip), compare_clips);
    return count;
}

void render_query(const Store *store, long long low, long long high) {
    Clip selected[MAX_CLIPS];
    int count = query_collect(store, low, high, selected);
    long long total = 0;
    for (int index = 0; index < count; index += 1) {
        total += selected[index].duration;
    }
    printf("QUERY %d %lld\n", count, total);
    for (int index = 0; index < count; index += 1) {
        Clip *clip = &selected[index];
        printf("C %s %lld %lld %c %lld %s %lld %lld\n", clip->id, clip->start,
               clip->duration, clip->kind, clip->gain, clip->filter,
               clip->intensity, clip->overlays);
    }
}

int filtered_count(const Store *store) {
    int count = 0;
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->clips[index].filter, "none") != 0) {
            count += 1;
        }
    }
    return count;
}

int kind_count(const Store *store, char kind) {
    int count = 0;
    for (int index = 0; index < store->count; index += 1) {
        if (store->clips[index].kind == kind) {
            count += 1;
        }
    }
    return count;
}
