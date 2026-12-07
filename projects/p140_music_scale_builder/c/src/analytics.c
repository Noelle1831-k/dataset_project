#include "app.h"

static void sort_counts(int *values, int count) {
    for (int index = 1; index < count; index += 1) {
        int key = values[index];
        int slot = index - 1;
        while (slot >= 0 && values[slot] > key) {
            values[slot + 1] = values[slot];
            slot -= 1;
        }
        values[slot + 1] = key;
    }
}

void analytics_stats(State *st, const Tokens *t) {
    if (t->ntok != 1) {
        out_err("SYNTAX");
        return;
    }
    int scales = st->nscales;
    if (scales == 0) {
        printf("STATS 0 0 0 0 0 0\n");
        return;
    }
    int counts[MAX_SCALES];
    int total = 0;
    int empty = 0;
    for (int index = 0; index < scales; index += 1) {
        int count = st->scales[index].ndeg;
        counts[index] = count;
        total += count;
        if (count == 0) {
            empty += 1;
        }
    }
    sort_counts(counts, scales);
    int mean = total / scales;
    int median = counts[(scales - 1) / 2];
    int maximum = counts[scales - 1];
    printf("STATS %d %d %d %d %d %d\n", scales, total, mean, median, maximum, empty);
    int index = 0;
    while (index < scales) {
        int value = counts[index];
        int groups = 0;
        while (index < scales && counts[index] == value) {
            groups += 1;
            index += 1;
        }
        printf("DIST %d %d\n", value, groups);
    }
}
