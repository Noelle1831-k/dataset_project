#include "app.h"

static long long median_of(long long *values, int size) {
    if (size == 0) {
        return 0;
    }
    for (int index = 1; index < size; index += 1) {
        long long key = values[index];
        int slot = index - 1;
        while (slot >= 0 && values[slot] > key) {
            values[slot + 1] = values[slot];
            slot -= 1;
        }
        values[slot + 1] = key;
    }
    if (size % 2 == 1) {
        return values[size / 2];
    }
    return (values[size / 2 - 1] + values[size / 2]) / 2;
}

static int count_over(Store *store) {
    int total = 0;
    for (int index = 0; index < store->count; index += 1) {
        Task *task = &store->items[index];
        if (task->budget > 0 && usage_bps(task) >= 10000) {
            total += 1;
        }
    }
    return total;
}

static int count_alerts(Store *store) {
    int total = 0;
    for (int index = 0; index < store->count; index += 1) {
        Task *task = &store->items[index];
        for (int slot = 0; slot < task->alarm_count; slot += 1) {
            if (task->alarms[slot] <= task->elapsed) {
                total += 1;
            }
        }
    }
    return total;
}

int cmd_stats(Store *store, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR ARGS\n");
        return 0;
    }
    long long values[MAX_TASKS];
    int size = 0;
    long long total = 0;
    int running = 0;
    for (int index = 0; index < store->count; index += 1) {
        Task *task = &store->items[index];
        total += task->elapsed;
        values[size] = task->elapsed;
        size += 1;
        if (task->since >= 0) {
            running += 1;
        }
    }
    long long n = store->count;
    long long mean = n > 0 ? total / n : 0;
    long long median = median_of(values, size);
    long long peak = 0;
    for (int index = 0; index < size; index += 1) {
        if (values[index] > peak) {
            peak = values[index];
        }
    }
    printf("STATS n=%lld total=%lld mean=%lld median=%lld max=%lld running=%d over=%d alerts=%d\n",
           n, total, mean, median, peak, running, count_over(store), count_alerts(store));
    return 1;
}
