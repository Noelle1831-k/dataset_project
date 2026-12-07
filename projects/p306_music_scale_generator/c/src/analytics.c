#include "app.h"

void cmd_stats(Store *store, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR ARG\n");
        return;
    }
    int indices[STORE_CAPACITY];
    int n = store_sorted_indices(store, indices);
    if (n == 0) {
        printf("STATS 0 0 0 0 0 -1 0\n");
        return;
    }
    int degrees_total = 0;
    int span_sum = 0;
    int spans[STORE_CAPACITY];
    int root_counts[12];
    memset(root_counts, 0, sizeof(root_counts));
    for (int pos = 0; pos < n; pos += 1) {
        const Scale *scale = &store->items[indices[pos]];
        degrees_total += scale->degrees;
        int span = scale_span(scale);
        span_sum += span;
        spans[pos] = span;
        root_counts[scale->root] += 1;
    }
    int span_mean = span_sum / n;
    for (int pos = 1; pos < n; pos += 1) {
        int key = spans[pos];
        int hole = pos - 1;
        while (hole >= 0 && spans[hole] > key) {
            spans[hole + 1] = spans[hole];
            hole -= 1;
        }
        spans[hole + 1] = key;
    }
    int median = 0;
    if (n % 2 == 1) {
        median = spans[n / 2];
    } else {
        median = (spans[n / 2 - 1] + spans[n / 2]) / 2;
    }
    int top_root = -1;
    int best_count = 0;
    for (int root = ROOT_MIN; root <= ROOT_MAX; root += 1) {
        int tally = root_counts[root];
        if (tally > best_count) {
            best_count = tally;
            top_root = root;
        }
    }
    int top_span = spans[n - 1];
    printf("STATS %d %d %d %d %d %d %d\n", n, degrees_total, span_sum, span_mean, median, top_root, top_span);
}
