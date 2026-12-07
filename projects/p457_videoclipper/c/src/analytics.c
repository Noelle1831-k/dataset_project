#include "app.h"

static int compare_values(const void *left_ptr, const void *right_ptr) {
    long long left = *((const long long *)left_ptr);
    long long right = *((const long long *)right_ptr);
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

void print_stats(Store *store) {
    long long values[MAX_CLIPS];
    int count = live_durations(store, values, MAX_CLIPS);
    if (count == 0) {
        printf("STATS count=0 total=0 mean=0 median=0 min=0 max=0\n");
        return;
    }
    long long total = 0;
    int index = 0;
    while (index < count) {
        total += values[index];
        index += 1;
    }
    qsort(values, (size_t)count, sizeof(long long), compare_values);
    long long smallest = values[0];
    long long largest = values[count - 1];
    long long mean = total / (long long)count;
    long long median = 0;
    int middle = count / 2;
    if (count % 2 == 1) {
        median = values[middle];
    } else {
        median = (values[middle - 1] + values[middle]) / 2;
    }
    printf("STATS count=%d total=%lld mean=%lld median=%lld min=%lld max=%lld\n",
        count, total, mean, median, smallest, largest);
}
