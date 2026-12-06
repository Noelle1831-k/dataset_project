#include "app.h"

static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int median_of(int values[], int n) {
    if (n == 0) {
        return 0;
    }
    qsort(values, (size_t)n, sizeof(int), cmp_int);
    return values[(n - 1) / 2];
}

static int mean_of(int total, int count) {
    if (count == 0) {
        return 0;
    }
    return total / count;
}

void analytics_stats(Store *st) {
    int total = st->size;
    int cultures = store_cultures(st);
    int sum = 0;
    int best = 0;
    int values[MAX_ITEMS];
    for (int i = 0; i < total; i += 1) {
        int score = st->items[i]->score;
        sum += score;
        values[i] = score;
        if (score > best) {
            best = score;
        }
    }
    printf("STATS %d %d %d %d %d %d\n", total, cultures, sum, mean_of(sum, total),
           median_of(values, total), best);
    const char *codes[4] = {"LIT", "MUS", "ART", "FILM"};
    for (int c = 0; c < 4; c += 1) {
        int count = 0;
        int group_sum = 0;
        int group_best = 0;
        int group_values[MAX_ITEMS];
        for (int i = 0; i < total; i += 1) {
            if (strcmp(st->items[i]->medium, codes[c]) != 0) {
                continue;
            }
            int score = st->items[i]->score;
            count += 1;
            group_sum += score;
            group_values[count - 1] = score;
            if (score > group_best) {
                group_best = score;
            }
        }
        printf("M %s %d %d %d %d %d\n", codes[c], count, group_sum, mean_of(group_sum, count),
               median_of(group_values, count), group_best);
    }
}
