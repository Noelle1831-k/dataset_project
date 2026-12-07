#include "app.h"

static int compare_ints(const void *left, const void *right) {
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

int analytics_median(const Store *store) {
    int values[MAX_TASKS];
    int count = 0;
    int index = 0;
    while (index < store->count) {
        values[count] = store->tasks[index].duration;
        count += 1;
        index += 1;
    }
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_ints);
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

int analytics_basis_points(int numerator, int denominator) {
    if (denominator <= 0) {
        return 0;
    }
    return (numerator * 10000) / denominator;
}

void analytics_print_stats(const Store *store) {
    int total = store->count;
    int pending = 0;
    int scheduled = 0;
    int done = 0;
    int all_duration = 0;
    int workload = 0;
    int done_duration = 0;
    int priority_sum = 0;
    int late = 0;
    int index = 0;
    while (index < store->count) {
        const Task *task = &store->tasks[index];
        all_duration += task->duration;
        priority_sum += task->priority;
        if (task->status == 0) {
            pending += 1;
            workload += task->duration;
        } else if (task->status == 1) {
            scheduled += 1;
            workload += task->duration;
        } else {
            done += 1;
            done_duration += task->duration;
            if (task->finish > task->deadline) {
                late += 1;
            }
        }
        index += 1;
    }
    printf("TOTAL %d\n", total);
    printf("PENDING %d\n", pending);
    printf("SCHEDULED %d\n", scheduled);
    printf("DONE %d\n", done);
    printf("DURATION %d\n", all_duration);
    printf("WORKLOAD %d\n", workload);
    printf("LATE %d\n", late);
    printf("MEDIAN_DURATION %d\n", analytics_median(store));
    printf("PRIORITY_BP %d\n", total > 0 ? (priority_sum * 1000) / total : 0);
    printf("COMPLETION_BP %d\n", analytics_basis_points(done, total));
    printf("UTILIZATION_BP %d\n", analytics_basis_points(done_duration, all_duration));
}
