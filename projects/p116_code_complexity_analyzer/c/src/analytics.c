#include "app.h"

static const char *GRADE_NAMES[5] = {
    "SIMPLE", "LOW", "MEDIUM", "HIGH", "CRITICAL"
};

int mean_of(const int *values, int count) {
    int idx = 0;
    int total = 0;
    if (count == 0) {
        return 0;
    }
    for (idx = 0; idx < count; idx += 1) {
        total += values[idx];
    }
    return total / count;
}

static int cmp_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int median_of(int *values, int count) {
    int middle = 0;
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), cmp_int);
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int grade_position(const char *grade) {
    int idx = 0;
    for (idx = 0; idx < 5; idx += 1) {
        if (strcmp(grade, GRADE_NAMES[idx]) == 0) {
            return idx;
        }
    }
    return 0;
}

void grade_counts(Item **items, int count, int *buckets) {
    int idx = 0;
    for (idx = 0; idx < 5; idx += 1) {
        buckets[idx] = 0;
    }
    for (idx = 0; idx < count; idx += 1) {
        int pos = grade_position(grade_of(score_of(items[idx])));
        buckets[pos] += 1;
    }
}

void cmd_stats(Store *store, char **tok, int count) {
    int total = 0;
    int idx = 0;
    int best_score = -1;
    int buckets[5];
    int *scores = NULL;
    Item *best = NULL;
    Item **items = NULL;
    if (!need_args(count, 1)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    (void)tok;
    total = store_size(store);
    items = (Item **)malloc(sizeof(Item *) * (size_t)(total + 1));
    scores = (int *)malloc(sizeof(int) * (size_t)(total + 1));
    if (items == NULL || scores == NULL) {
        free(items);
        free(scores);
        printf("ERR CAPACITY\n");
        return;
    }
    total = store_sorted(store, items);
    for (idx = 0; idx < total; idx += 1) {
        int score = score_of(items[idx]);
        scores[idx] = score;
        if (score > best_score) {
            best_score = score;
            best = items[idx];
        }
    }
    grade_counts(items, total, buckets);
    printf("STATS %d\n", total);
    printf("AVG %d\n", mean_of(scores, total));
    printf("MEDIAN %d\n", median_of(scores, total));
    if (best == NULL) {
        printf("MAX 0 -\n");
    } else {
        printf("MAX %d %s\n", best_score, best->id);
    }
    printf("GCOUNT %d %d %d %d %d\n", buckets[0], buckets[1], buckets[2],
           buckets[3], buckets[4]);
    free(items);
    free(scores);
}
