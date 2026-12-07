#include "common.h"

static int compare_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

int64_t met_total(Registry *reg) {
    return reg_total_points(reg);
}

int met_mean(Registry *reg) {
    if (reg->car_count == 0) {
        return 0;
    }
    return (int)(met_total(reg) / (int64_t)reg->car_count);
}

int met_median(Registry *reg) {
    int values[REG_MAX_CARS];
    Car cars[REG_MAX_CARS];
    int count = reg_list(reg, cars);
    if (count == 0) {
        return 0;
    }
    for (int i = 0; i < count; i++) {
        values[i] = cars[i].points;
    }
    qsort(values, (size_t)count, sizeof(int), compare_int);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (int)(((int64_t)values[middle - 1] + values[middle]) / 2);
}

void met_summary(Registry *reg, char *out) {
    snprintf(out, OUT_LINE, "SUMMARY cars=%d total=%" PRId64 " mean=%d median=%d races=%" PRId64,
             reg->car_count, met_total(reg), met_mean(reg), met_median(reg),
             reg_total_races(reg));
}
