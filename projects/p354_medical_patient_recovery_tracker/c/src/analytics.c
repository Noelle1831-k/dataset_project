#include "app.h"

static int compare_scores(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static long long total_of(const Patient *records, int count) {
    long long total = 0;
    int i = 0;
    while (i < count) {
        total += score_of(&records[i]);
        i += 1;
    }
    return total;
}

static long long average_of(const Patient *records, int count) {
    if (count == 0) {
        return 0;
    }
    return total_of(records, count) / (long long)count;
}

static long long median_of(const Patient *records, int count) {
    if (count == 0) {
        return 0;
    }
    long long *scores = (long long *)malloc((size_t)count * sizeof(long long));
    if (scores == NULL) {
        return 0;
    }
    int i = 0;
    while (i < count) {
        scores[i] = score_of(&records[i]);
        i += 1;
    }
    qsort(scores, (size_t)count, sizeof(long long), compare_scores);
    long long value = scores[(count - 1) / 2];
    free(scores);
    return value;
}

static void extremes(const Patient *records, int count, long long *low, long long *high) {
    *low = 0;
    *high = 0;
    if (count == 0) {
        return;
    }
    long long best_low = score_of(&records[0]);
    long long best_high = best_low;
    int i = 1;
    while (i < count) {
        long long value = score_of(&records[i]);
        if (value < best_low) {
            best_low = value;
        }
        if (value > best_high) {
            best_high = value;
        }
        i += 1;
    }
    *low = best_low;
    *high = best_high;
}

static void tier_counts(const Patient *records, int count, long long counts[4]) {
    counts[0] = 0;
    counts[1] = 0;
    counts[2] = 0;
    counts[3] = 0;
    int i = 0;
    while (i < count) {
        char letter = tier_of(score_of(&records[i]));
        if (letter == 'A') {
            counts[0] += 1;
        } else if (letter == 'B') {
            counts[1] += 1;
        } else if (letter == 'C') {
            counts[2] += 1;
        } else {
            counts[3] += 1;
        }
        i += 1;
    }
}

static int best_index(const Patient *records, int count) {
    if (count == 0) {
        return -1;
    }
    long long best = score_of(&records[0]);
    int index = 0;
    int i = 1;
    while (i < count) {
        long long value = score_of(&records[i]);
        if (value > best) {
            best = value;
            index = i;
        }
        i += 1;
    }
    return index;
}

void run_stats(Store *store, char *args[], int argc) {
    if (argc > 1) {
        printf("ERR ARGS\n");
        return;
    }
    char plan[MAX_PLAN];
    snprintf(plan, (size_t)MAX_PLAN, "%s", "*");
    if (argc == 1) {
        if (strcmp(args[0], "*") != 0 && !valid_plan(args[0])) {
            printf("ERR PLAN\n");
            return;
        }
        snprintf(plan, (size_t)MAX_PLAN, "%s", args[0]);
    }
    int cap = store->count;
    if (cap < 0) {
        cap = 0;
    }
    Patient *records = NULL;
    if (cap > 0) {
        records = (Patient *)malloc((size_t)cap * sizeof(Patient));
        if (records == NULL) {
            printf("COUNT 0\nAVG_SCORE NONE\n");
            return;
        }
    }
    int count = 0;
    if (records != NULL) {
        count = store_filter_plan(store, plan, records, cap);
    }
    printf("COUNT %d\n", count);
    if (count == 0) {
        printf("AVG_SCORE NONE\n");
        printf("MEDIAN_SCORE NONE\n");
        printf("MIN_SCORE NONE\n");
        printf("MAX_SCORE NONE\n");
        printf("TIERS A 0 B 0 C 0 D 0\n");
        printf("TOP NONE\n");
        if (records != NULL) {
            free(records);
        }
        return;
    }
    long long low = 0;
    long long high = 0;
    extremes(records, count, &low, &high);
    long long counts[4];
    tier_counts(records, count, counts);
    printf("AVG_SCORE %lld\n", average_of(records, count));
    printf("MEDIAN_SCORE %lld\n", median_of(records, count));
    printf("MIN_SCORE %lld\n", low);
    printf("MAX_SCORE %lld\n", high);
    printf("TIERS A %lld B %lld C %lld D %lld\n",
           counts[0], counts[1], counts[2], counts[3]);
    int top = best_index(records, count);
    printf("TOP %s %lld\n", records[top].id, score_of(&records[top]));
    free(records);
}
