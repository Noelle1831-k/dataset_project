#include "app.h"

int analytics_mean_floor(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

static int compare_int(const void *left, const void *right) {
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

int analytics_median(const int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int *ordered = (int *)malloc(sizeof(int) * (size_t)count);
    if (ordered == NULL) {
        return 0;
    }
    int index = 0;
    while (index < count) {
        ordered[index] = values[index];
        index += 1;
    }
    qsort(ordered, (size_t)count, sizeof(int), compare_int);
    int middle = count / 2;
    int result = 0;
    if (count % 2 == 1) {
        result = ordered[middle];
    } else {
        result = (ordered[middle - 1] + ordered[middle]) / 2;
    }
    free(ordered);
    return result;
}

void analytics_stats(Store *store, int argc, char **argv) {
    (void)argv;
    if (!exact_args(argc, 0)) {
        printf("ERR ARGS\n");
        return;
    }
    int total = store_count(store);
    int open_count = 0;
    int high_count = 0;
    int severity_sum = 0;
    int confidence_sum = 0;
    int confidences[CAPACITY];
    int index = 0;
    while (index < total) {
        const Threat *record = &store->items[index];
        if (record->status == 0) {
            open_count += 1;
        }
        if (record->severity >= 4 && record->confidence >= 8000) {
            high_count += 1;
        }
        severity_sum += record->severity;
        confidence_sum += record->confidence;
        confidences[index] = record->confidence;
        index += 1;
    }
    int average_severity = analytics_mean_floor(severity_sum * 100, total);
    int average_confidence = analytics_mean_floor(confidence_sum, total);
    int median = analytics_median(confidences, total);
    printf("STATS %d %d %d %d %d %d\n", total, open_count, high_count,
           average_severity, average_confidence, median);
}
