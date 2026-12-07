/* Network-wide integer aggregates and fixed-order report formatting. */

#include "app.h"

static int compare_fares(const void *left, const void *right)
{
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

static void mode_row(const Store *store, const char *mode, int *count, int *capacity, int *fares)
{
    int index = 0;
    *count = 0;
    *capacity = 0;
    *fares = 0;
    for (index = 0; index < store->count; index++) {
        if (strcmp(store->items[index].mode, mode) != 0) {
            continue;
        }
        (*count)++;
        *capacity += store->items[index].capacity;
        *fares += store->items[index].fare;
    }
}

void cmd_stats(Store *store)
{
    int fares[MAX_VEHICLES];
    int total = store_count(store);
    int capacity = 0;
    int fare_sum = 0;
    int mean = 0;
    int median = 0;
    int index = 0;
    const char *modes[3] = {"bus", "train", "taxi"};
    for (index = 0; index < total; index++) {
        capacity += store->items[index].capacity;
        fare_sum += store->items[index].fare;
        fares[index] = store->items[index].fare;
    }
    if (total > 0) {
        mean = fare_sum / total;
        qsort(fares, (size_t)total, sizeof(int), compare_fares);
        median = fares[(total - 1) / 2];
    }
    printf("COUNT %d\n", total);
    printf("TOTAL_CAPACITY %d\n", capacity);
    printf("FARE_SUM %d\n", fare_sum);
    printf("FARE_MEAN %d\n", mean);
    printf("FARE_MEDIAN %d\n", median);
    printf("LINES %d\n", count_lines(store));
    for (index = 0; index < 3; index++) {
        int count = 0;
        int mode_capacity = 0;
        int mode_fares = 0;
        mode_row(store, modes[index], &count, &mode_capacity, &mode_fares);
        printf("MODE %s %d %d %d\n", modes[index], count, mode_capacity, mode_fares);
    }
}
