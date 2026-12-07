#include "app.h"

int floor_log2(int value) {
    int bits = 0;
    int current = value;
    while (current > 1) {
        current /= 2;
        bits += 1;
    }
    return bits;
}

int ranking_capacity(const Profile *profile) {
    int size = pool_size(profile->classes, profile->noambig);
    int bits = floor_log2(size);
    return profile->length * bits + bits;
}

static int compare_rank(const void *left, const void *right) {
    const Profile *a = (const Profile *)left;
    const Profile *b = (const Profile *)right;
    int capacity_a = ranking_capacity(a);
    int capacity_b = ranking_capacity(b);
    if (capacity_a != capacity_b) {
        if (capacity_a > capacity_b) {
            return -1;
        }
        return 1;
    }
    return strcmp(a->name, b->name);
}

int ranking_top(Store *store, int limit, Profile out[MAX_PROFILES]) {
    int count = store->count;
    int index = 0;
    while (index < count) {
        out[index] = store->profiles[index];
        index += 1;
    }
    qsort(out, (size_t)count, sizeof(Profile), compare_rank);
    if (limit < count) {
        return limit;
    }
    return count;
}
