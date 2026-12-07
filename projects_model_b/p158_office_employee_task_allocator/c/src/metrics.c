#include "common.h"

static int cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

int64_t met_mean_x100(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < count; ++index) {
        total += values[index];
    }
    return total * 100 / count;
}

int64_t met_median_x100(int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), cmp_i64);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle] * 100;
    }
    return (values[middle - 1] + values[middle]) * 50;
}

int64_t met_percentile_x100(int64_t *values, int count, int64_t percent) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), cmp_i64);
    int64_t index = (int64_t)(count - 1) * percent / 100;
    return values[index] * 100;
}

int64_t met_outliers(const int64_t *loads, int count) {
    int64_t mean_load = met_mean_x100(loads, count);
    int64_t count_out = 0;
    for (int index = 0; index < count; ++index) {
        if (loads[index] * 100 > mean_load * 3 / 2) {
            count_out += 1;
        }
    }
    return count_out;
}

StatusCode met_report(Registry *reg) {
    Counts counts = reg_counts(reg);
    int64_t assigned = reg_assigned_effort(reg);
    int64_t capacity = reg_total_capacity(reg);
    int64_t utilization = capacity == 0 ? 0 : assigned * 10000 / capacity;
    int64_t skills[MAX_EMP];
    int64_t loads[MAX_EMP];
    int64_t efforts[MAX_TASK];
    int employee_count = 0;
    int task_count = 0;
    for (int index = 0; index < MAX_EMP; ++index) {
        if (!reg->emps[index].used) {
            continue;
        }
        skills[employee_count] = reg->emps[index].skill;
        loads[employee_count] = reg->emps[index].load;
        employee_count += 1;
    }
    for (int index = 0; index < MAX_TASK; ++index) {
        if (reg->tasks[index].used) {
            efforts[task_count++] = reg->tasks[index].effort;
        }
    }
    int64_t median = met_median_x100(loads, employee_count);
    int64_t p90 = met_percentile_x100(efforts, task_count, 90);
    printf("REPORT employees=%" PRId64 " tasks=%" PRId64 " open=%" PRId64
           " active=%" PRId64 " complete=%" PRId64 "\n",
           counts.employees, counts.tasks, counts.open, counts.active,
           counts.complete);
    printf("UTIL bps=%" PRId64 "\n", utilization);
    printf("SKILL_MEAN x100=%" PRId64 "\n", met_mean_x100(skills, employee_count));
    printf("LOAD_MEDIAN x100=%" PRId64 "\n", median);
    printf("EFFORT_P90 x100=%" PRId64 "\n", p90);
    printf("OUTLIERS count=%" PRId64 "\n", met_outliers(loads, employee_count));
    return ST_OK;
}
