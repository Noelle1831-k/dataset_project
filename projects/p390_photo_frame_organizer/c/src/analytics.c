#include "app.h"

static int ratings_buffer[MAX_FRAMES];

static long long total_of(Store *store) {
    long long total = 0;
    for (int i = 0; i < store->orderCount; i += 1) {
        total += (long long)store->frames[store->order[i]].rating;
    }
    return total;
}

static long long mean_floor(Store *store) {
    if (store->orderCount == 0) {
        return 0;
    }
    return total_of(store) / (long long)store->orderCount;
}

static long long median_floor(Store *store) {
    if (store->orderCount == 0) {
        return 0;
    }
    int count = 0;
    for (int i = 0; i < store->orderCount; i += 1) {
        ratings_buffer[count] = store->frames[store->order[i]].rating;
        count += 1;
    }
    for (int i = 0; i < count; i += 1) {
        int best = i;
        for (int j = i + 1; j < count; j += 1) {
            if (ratings_buffer[j] < ratings_buffer[best]) {
                best = j;
            }
        }
        if (best != i) {
            int tmp = ratings_buffer[i];
            ratings_buffer[i] = ratings_buffer[best];
            ratings_buffer[best] = tmp;
        }
    }
    if (count % 2 == 1) {
        return (long long)ratings_buffer[count / 2];
    }
    long long low = (long long)ratings_buffer[count / 2 - 1];
    long long high = (long long)ratings_buffer[count / 2];
    return (low + high) / 2;
}

static int outlier_count(Store *store, int threshold) {
    int total = 0;
    for (int i = 0; i < store->orderCount; i += 1) {
        if (store->frames[store->order[i]].rating >= threshold) {
            total += 1;
        }
    }
    return total;
}

void cmd_stats(Store *store) {
    long long mean = mean_floor(store);
    long long median = median_floor(store);
    int hot = outlier_count(store, 8000);
    printf("STATS %d %d %lld %lld %lld %lld\n",
        store->orderCount,
        store->catCount,
        store->tagsTotal,
        store->applied,
        mean,
        median);
    printf("HOT %d MEAN %lld MEDIAN %lld\n", hot, mean, median);
}
