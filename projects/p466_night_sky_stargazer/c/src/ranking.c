#include "app.h"

static int g_rank_key = 0;

int rank_key_index(const char *key) {
    if (strcmp(key, "mag") == 0) {
        return 0;
    }
    if (strcmp(key, "ra") == 0) {
        return 1;
    }
    if (strcmp(key, "dec") == 0) {
        return 2;
    }
    return -1;
}

long long rank_key_value(const Star *star, int key) {
    if (key == 0) {
        return star->mag;
    }
    if (key == 1) {
        return star->ra;
    }
    return star->dec;
}

static int by_rank_key(const void *left, const void *right) {
    const Star *a = (const Star *)left;
    const Star *b = (const Star *)right;
    long long av = rank_key_value(a, g_rank_key);
    long long bv = rank_key_value(b, g_rank_key);
    if (av != bv) {
        if (av > bv) {
            return -1;
        }
        return 1;
    }
    return strcmp(a->sid, b->sid);
}

int rank_topk(Store *store, long long k, int key, Star *out) {
    int i = 0;
    int total = 0;
    if (k < 0) {
        return 0;
    }
    while (i < store->count) {
        out[total] = store->stars[i];
        total += 1;
        i += 1;
    }
    g_rank_key = key;
    qsort(out, (size_t)total, sizeof(Star), by_rank_key);
    if (k == 0) {
        return 0;
    }
    if (k < (long long)total) {
        total = (int)k;
    }
    return total;
}
