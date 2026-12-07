#include "app.h"

static int compare_ints(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

int mean_value(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int total = 0;
    int index = 0;
    while (index < count) {
        total += values[index];
        index += 1;
    }
    return total / count;
}

int median_value(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int copy[MAX_TRACKS];
    int index = 0;
    while (index < count) {
        copy[index] = values[index];
        index += 1;
    }
    qsort(copy, (size_t)count, sizeof(int), compare_ints);
    int middle = count / 2;
    if (count % 2 == 1) {
        return copy[middle];
    }
    return (copy[middle - 1] + copy[middle]) / 2;
}

void stats_print(const Store *store) {
    int tempos[MAX_TRACKS];
    int levels[MAX_TRACKS];
    int scores[MAX_TRACKS];
    int index = 0;
    while (index < store->count) {
        tempos[index] = store->tracks[index].tempo;
        levels[index] = store->tracks[index].level;
        scores[index] = store->tracks[index].score;
        index += 1;
    }
    int max_score = 0;
    int min_score = 0;
    if (store->count > 0) {
        max_score = scores[0];
        min_score = scores[0];
        index = 1;
        while (index < store->count) {
            if (scores[index] > max_score) {
                max_score = scores[index];
            }
            if (scores[index] < min_score) {
                min_score = scores[index];
            }
            index += 1;
        }
    }
    printf("STATS tracks=%d notes=%d harmony=%d avg_tempo=%d median_tempo=%d "
           "avg_level=%d max_score=%d min_score=%d\n",
           store->count, store_total_notes(store),
           store_total_harmony(store), mean_value(tempos, store->count),
           median_value(tempos, store->count),
           mean_value(levels, store->count), max_score, min_score);
}
