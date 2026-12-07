#include "common.h"

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int64_t met_mean(const int64_t *values, int count) {
    int64_t total = 0;
    int index;
    if (count <= 0) return 0;
    for (index = 0; index < count; ++index) total += values[index];
    return total / count;
}

int64_t met_median(const int64_t *values, int count) {
    int64_t ordered[MAX_EMPLOYEES];
    int middle;
    if (count <= 0) return 0;
    memcpy(ordered, values, (size_t)count * sizeof(int64_t));
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_values);
    middle = count / 2;
    if (count % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

int64_t met_percentile90(const int64_t *values, int count) {
    int64_t ordered[MAX_EMPLOYEES];
    int index;
    if (count <= 0) return 0;
    memcpy(ordered, values, (size_t)count * sizeof(int64_t));
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_values);
    index = (9 * count + 9) / 10 - 1;
    return ordered[index];
}

void met_summary(const Registry *registry, const int64_t *loads, int count, char *buffer, size_t size) {
    int64_t employees;
    int64_t tasks;
    int64_t open_tasks;
    int64_t total = 0;
    int index;
    for (index = 0; index < count; ++index) total += loads[index];
    reg_counts(registry, &employees, &tasks, &open_tasks);
    snprintf(buffer, size,
             "SUMMARY employees=%" PRId64 " tasks=%" PRId64 " open=%" PRId64
             " total_load=%" PRId64 " mean_load=%" PRId64 " median_load=%" PRId64
             " p90_load=%" PRId64,
             employees, tasks, open_tasks, total, met_mean(loads, count),
             met_median(loads, count), met_percentile90(loads, count));
}

void met_employee(const Employee *employee, int64_t load, char *buffer, size_t size) {
    snprintf(buffer, size,
             "EMP emp=%s name=%s skill=%" PRId64 " capacity=%" PRId64
             " load=%" PRId64 " util=%" PRId64,
             employee->emp_id, employee->name, employee->skill, employee->capacity,
             load, dom_utilization(load, employee->capacity));
}
