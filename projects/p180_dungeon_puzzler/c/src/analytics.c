#include "app.h"

static int compare_int(const void *leftPtr, const void *rightPtr) {
    int left = *(const int *)leftPtr;
    int right = *(const int *)rightPtr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int mean_of(const int *values, int count) {
    int total = 0;
    int i;
    if (count <= 0) {
        return 0;
    }
    for (i = 0; i < count; i += 1) {
        total += values[i];
    }
    return total / count;
}

static int median_of(int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_int);
    return values[(count - 1) / 2];
}

static int hard_count(const Store *store) {
    int count = 0;
    int i;
    for (i = 0; i < store->count; i += 1) {
        if (store->items[i].difficulty >= 70) {
            count += 1;
        }
    }
    return count;
}

void do_stats(Store *store) {
    int diffs[MAX_PUZZLES];
    int solved = 0;
    int maximum = 0;
    int i;
    for (i = 0; i < store->count; i += 1) {
        diffs[i] = store->items[i].difficulty;
        if (store->items[i].solved == 1) {
            solved += 1;
        }
        if (diffs[i] > maximum) {
            maximum = diffs[i];
        }
    }
    printf("STATS %d %d %d %d %d %d %d %d %d\n", store->count, solved, store->score,
           store->gold, store->moves, mean_of(diffs, store->count),
           median_of(diffs, store->count), maximum, hard_count(store));
}

void do_state(Store *store, History *hist) {
    printf("STATE %d %d %d %d %d %d %d\n", store->room, store->rooms, store->gold,
           store->score, store->moves, store->seq, history_size(hist));
}
