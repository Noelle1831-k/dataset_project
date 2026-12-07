#include "app.h"

int median_of(const int *values, int size) {
    if (size == 0) {
        return 0;
    }
    int middle = size / 2;
    if (size % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int days_required(int total) {
    return (total + DAY_CAPACITY - 1) / DAY_CAPACITY;
}

void print_stats(const Store *store) {
    int count = store_count(store);
    if (count == 0) {
        printf("STATS 0 0 0 0\n");
        printf("PRIO 0 0 0 0 0\n");
        printf("CAP 0 none 0\n");
        printf("LOAD 0 0\n");
        return;
    }
    int total = sum_durations(store);
    int mean = total / count;
    int values[MAX_TASKS];
    int size = 0;
    sorted_durations(store, values, &size);
    int median = median_of(values, size);
    int counts[5];
    priority_counts(store, counts);
    int days = days_required(total);
    LoadInfo load = classify_load(store);
    Tightest tight = tightest_slack(store);
    printf("STATS %d %d %d %d\n", count, total, mean, median);
    printf("PRIO %d %d %d %d %d\n", counts[0], counts[1], counts[2], counts[3], counts[4]);
    printf("CAP %d %s %d\n", days, tight.found ? tight.id : "none", tight.slack);
    printf("LOAD %d %d\n", load.heavy, load.urgent);
}
