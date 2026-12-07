#include "app.h"

static int compare_area(const void *left, const void *right) {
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

void run_stats(Store *store, Lines *lines) {
    int count = 0;
    DecoRecord *records = store_records(store, &count);
    long long total = 0;
    int distinct_colors = 0;
    int smallest = 0;
    int largest = 0;
    int median = 0;
    int *areas = NULL;
    if (count > 0) {
        areas = (int *)malloc((size_t)count * sizeof(int));
    }
    for (int i = 0; i < count; ++i) {
        total += records[i].area;
        areas[i] = records[i].area;
        bool seen = false;
        for (int j = 0; j < i; ++j) {
            if (strcmp(records[j].color, records[i].color) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            distinct_colors += 1;
        }
    }
    long long mean = 0;
    if (count > 0) {
        qsort(areas, (size_t)count, sizeof(int), compare_area);
        mean = total / (long long)count;
        median = areas[(count - 1) / 2];
        smallest = areas[0];
        largest = areas[count - 1];
    }
    char buffer[LINE_BUFFER];
    snprintf(buffer, LINE_BUFFER, "STATS %d %d %lld %lld %d %d %d %d",
             count, store->asset_count, total, mean, median, smallest, largest, distinct_colors);
    lines_push(lines, buffer);
    free(records);
    free(areas);
}
