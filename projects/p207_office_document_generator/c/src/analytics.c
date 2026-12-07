#include "app.h"

static int compare_ints(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int median_cost(int *costs, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(costs, (size_t)count, sizeof(int), compare_ints);
    return costs[(count - 1) / 2];
}

static int outlier_count(const int *costs, int count, int mean) {
    if (count == 0) {
        return 0;
    }
    int limit = mean * 2;
    int outliers = 0;
    int i = 0;
    while (i < count) {
        if (costs[i] > limit) {
            outliers += 1;
        }
        i += 1;
    }
    return outliers;
}

StatLine summarize(State *state) {
    StatLine stats;
    stats.docs = state->doc_count;
    stats.blocks = 0;
    stats.units = 0;
    int i = 0;
    while (i < state->doc_count) {
        stats.blocks += state->docs[i].block_count;
        stats.units += doc_cost(&state->docs[i]);
        i += 1;
    }
    int capacity = MAX_DOCS * MAX_BLOCKS;
    int *costs = (int *)malloc((size_t)capacity * sizeof(int));
    int count = 0;
    if (costs != NULL) {
        count = collect_costs(state, costs, capacity);
    }
    stats.mean = 0;
    if (stats.docs > 0) {
        stats.mean = stats.units / stats.docs;
    }
    int block_mean = 0;
    if (stats.blocks > 0) {
        block_mean = stats.units / stats.blocks;
    }
    stats.median = median_cost(costs, count);
    stats.outliers = outlier_count(costs, count, block_mean);
    if (costs != NULL) {
        free(costs);
    }
    return stats;
}

void format_stats(const StatLine *stats, char *out, size_t size) {
    snprintf(out, size, "STATS docs=%d blocks=%d units=%d mean=%d median=%d outliers=%d",
             stats->docs, stats->blocks, stats->units, stats->mean,
             stats->median, stats->outliers);
}
