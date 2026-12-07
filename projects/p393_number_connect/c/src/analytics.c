#include "app.h"

int analytics_complete(const Store *store) {
    if (!store->initialized) {
        return 0;
    }
    return store->path_len == store->target;
}

int analytics_score(const Store *store) {
    int total = 100 * store->path_len + store_path_sum(store);
    if (analytics_complete(store)) {
        total += 1000;
    }
    return total;
}

int analytics_placed(const Store *store) {
    return query_count_occupied(store);
}

int analytics_average(const Store *store) {
    int count = 0;
    int total = 0;
    for (int r = 1; r <= store->rows; r += 1) {
        for (int c = 1; c <= store->cols; c += 1) {
            int value = store_get(store, r, c);
            if (value > 0) {
                count += 1;
                total += value;
            }
        }
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

void analytics_stats(const Store *store, const History *hist, int values[10]) {
    values[0] = store->rows;
    values[1] = store->cols;
    values[2] = store->target;
    values[3] = analytics_placed(store);
    values[4] = store->path_len;
    values[5] = hist->steps;
    values[6] = hist->undos;
    values[7] = analytics_score(store);
    values[8] = analytics_complete(store) ? 1 : 0;
    values[9] = analytics_average(store);
}
