#include "app.h"

typedef struct {
    char name[MAX_NAME + 1];
    long long value;
} RankPair;

static int better_pair(const RankPair *left, const RankPair *right) {
    if (left->value != right->value) {
        return left->value > right->value;
    }
    return strcmp(left->name, right->name) < 0;
}

static void swap_pair(RankPair *left, RankPair *right) {
    RankPair temp = *left;
    *left = *right;
    *right = temp;
}

static void rank_pairs(const Store *store, RankPair *pairs, int *count) {
    int total = store_size(store);
    *count = total;
    for (int i = 0; i < total; i += 1) {
        snprintf(pairs[i].name, sizeof(pairs[i].name), "%s", store->items[i].name);
        pairs[i].value = store->items[i].value;
    }
    for (int i = 0; i < total; i += 1) {
        int best = i;
        for (int j = i + 1; j < total; j += 1) {
            if (better_pair(&pairs[j], &pairs[best])) {
                best = j;
            }
        }
        if (best != i) {
            swap_pair(&pairs[i], &pairs[best]);
        }
    }
}

void cmd_top(const Store *store, int limit, char *out, size_t out_cap) {
    RankPair pairs[MAX_VARS];
    int count = 0;
    rank_pairs(store, pairs, &count);
    int returned = count;
    if (limit < returned) {
        returned = limit;
    }
    size_t used = 0;
    used += (size_t)snprintf(out + used, out_cap - used, "TOP %d", returned);
    for (int i = 0; i < returned && used < out_cap; i += 1) {
        used += (size_t)snprintf(out + used, out_cap - used, "\nRANK %d %s %lld", i + 1, pairs[i].name, pairs[i].value);
    }
}
