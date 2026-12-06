#include "app.h"

static int compare_int(const void *pa, const void *pb) {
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

int lower_median(int *values, int total) {
    if (total == 0) {
        return 0;
    }
    qsort(values, (size_t)total, sizeof(int), compare_int);
    int mid = total / 2;
    if (total % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

const char *progress_band(int mastery) {
    if (mastery >= MASTERED_AT) {
        return "mastered";
    }
    if (mastery >= 40) {
        return "familiar";
    }
    if (mastery > 0) {
        return "learning";
    }
    return "new";
}

void do_stats(Store *store, char (*args)[TOKEN_MAX], int nargs) {
    if (nargs != 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    (void)args;
    static int masteries[MAX_PHRASES];
    int total = store->count;
    int mastery_sum = 0;
    int mastered = 0;
    int cat_count[CAT_COUNT];
    int cat_sum[CAT_COUNT];
    int slot = 0;
    while (slot < CAT_COUNT) {
        cat_count[slot] = 0;
        cat_sum[slot] = 0;
        slot += 1;
    }
    int i = 0;
    while (i < total) {
        const Record *rec = store->items[i];
        masteries[i] = rec->mastery;
        mastery_sum += rec->mastery;
        if (rec->mastery >= MASTERED_AT) {
            mastered += 1;
        }
        slot = category_index(rec->cat);
        if (slot >= 0) {
            cat_count[slot] += 1;
            cat_sum[slot] += rec->mastery;
        }
        i += 1;
    }
    int avg = 0;
    if (total != 0) {
        avg = mastery_sum / total;
    }
    int median = lower_median(masteries, total);
    printf("TOTAL %d\n", total);
    printf("MASTERED %d\n", mastered);
    printf("AVG %d\n", avg);
    printf("MEDIAN %d\n", median);
    slot = 0;
    while (slot < CAT_COUNT) {
        int cat_avg = 0;
        if (cat_count[slot] != 0) {
            cat_avg = cat_sum[slot] / cat_count[slot];
        }
        printf("CAT %s %d %d\n", CATEGORIES[slot], cat_count[slot], cat_avg);
        slot += 1;
    }
    (void)progress_band;
}
