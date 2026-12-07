#include "app.h"

static int compare_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

static int median_score(const int *scores, size_t length) {
    if (length == 0) {
        return 0;
    }
    if (length % 2 == 1) {
        return scores[length / 2];
    }
    return (scores[length / 2 - 1] + scores[length / 2]) / 2;
}

static int find_name(char (*items)[32], int count, const char *name) {
    int index = 0;
    while (index < count) {
        if (strcmp(items[index], name) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

void stats_report(const Store *store, FILE *out) {
    size_t n = store->records.len;
    if (n == 0) {
        fprintf(out, "COUNT 0\nACTIVE 0\nSCORE_SUM 0\nSCORE_MEAN 0\n");
        fprintf(out, "SCORE_MEDIAN 0\nSCORE_MIN 0\nSCORE_MAX 0\n");
        fprintf(out, "DISTINCT_CITY 0\nDUP_NAMES 0\nTOP_CITY -\n");
        return;
    }
    RecordVec records;
    store_collect(store, &records);
    int *scores = malloc(n * sizeof(int));
    int *counts = calloc(n, sizeof(int));
    char (*cities)[32] = malloc(n * sizeof(*cities));
    char (*names)[32] = malloc(n * sizeof(*names));
    size_t city_count = 0;
    size_t name_count = 0;
    long long total = 0;
    int active = 0;
    size_t index = 0;
    while (index < n) {
        Record *record = &records.items[index];
        scores[index] = record->score;
        total += record->score;
        active += record->active;
        int city = find_name(cities, (int)city_count, record->city);
        if (city < 0) {
            snprintf(cities[city_count], 32, "%s", record->city);
            city = (int)city_count;
            city_count += 1;
        }
        counts[city] += 1;
        if (find_name(names, (int)name_count, record->name) < 0) {
            snprintf(names[name_count], 32, "%s", record->name);
            name_count += 1;
        }
        index += 1;
    }
    qsort(scores, n, sizeof(int), compare_int);
    size_t top = 0;
    index = 1;
    while (index < city_count) {
        if (counts[index] > counts[top] ||
            (counts[index] == counts[top] && strcmp(cities[index], cities[top]) < 0)) {
            top = index;
        }
        index += 1;
    }
    fprintf(out, "COUNT %d\n", (int)n);
    fprintf(out, "ACTIVE %d\n", active);
    fprintf(out, "SCORE_SUM %lld\n", total);
    fprintf(out, "SCORE_MEAN %lld\n", total / (long long)n);
    fprintf(out, "SCORE_MEDIAN %d\n", median_score(scores, n));
    fprintf(out, "SCORE_MIN %d\n", scores[0]);
    fprintf(out, "SCORE_MAX %d\n", scores[n - 1]);
    fprintf(out, "DISTINCT_CITY %d\n", (int)city_count);
    fprintf(out, "DUP_NAMES %d\n", (int)(n - name_count));
    fprintf(out, "TOP_CITY %s\n", cities[top]);
    free(scores);
    free(counts);
    free(cities);
    free(names);
    free(records.items);
}
