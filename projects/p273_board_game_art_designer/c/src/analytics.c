#include "app.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int median_value(int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_ints);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static const Asset *best_asset(const State *store) {
    if (store->count <= 0) {
        return NULL;
    }
    const Asset *best = &store->items[0];
    for (int i = 1; i < store->count; ++i) {
        const Asset *candidate = &store->items[i];
        if (asset_compare_values(candidate, best) < 0) {
            best = candidate;
        }
    }
    return best;
}

void stats_command(State *store, const Tokens *tokens) {
    if (tokens->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int count = store->count;
    if (count == 0) {
        printf("STATS 0 0 0 0 0 0 0 0\n");
        return;
    }
    int complexity_sum = 0;
    int score_sum = 0;
    int layer_sum = 0;
    int palettes[9];
    int complexities[MAX_ASSETS];
    for (int i = 0; i < 9; ++i) {
        palettes[i] = 0;
    }
    for (int i = 0; i < count; ++i) {
        const Asset *asset = &store->items[i];
        complexity_sum += asset->complexity;
        score_sum += asset_score(asset);
        layer_sum += asset->layer;
        complexities[i] = asset->complexity;
        if (asset->palette >= 0 && asset->palette <= 8) {
            palettes[asset->palette] = 1;
        }
    }
    int mean_bp = complexity_sum * 10000 / count;
    int median = median_value(complexities, count);
    int distinct = 0;
    for (int i = 0; i < 9; ++i) {
        distinct += palettes[i];
    }
    int layer_bp = layer_sum * 10000 / count;
    const Asset *best = best_asset(store);
    printf("STATS %d %d %d %d %d %d %d %d\n", count, complexity_sum, mean_bp,
           median, score_sum, best->id, distinct, layer_bp);
}
