#include "common.h"

static int srch_rank_compare(const void *left, const void *right)
{
    const DriftDriver *a = (const DriftDriver *)left;
    const DriftDriver *b = (const DriftDriver *)right;
    if (a->total != b->total) {
        return a->total > b->total ? -1 : 1;
    }
    if (a->best != b->best) {
        return a->best > b->best ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int srch_i64_asc(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void srch_sort_i64(int64_t *values, int count)
{
    qsort(values, (size_t)count, sizeof(int64_t), srch_i64_asc);
}

void srch_filter(const Registry *reg, int64_t min_total, const char *car_class, Output *out)
{
    DriftDriver rows[MAX_DRIVERS];
    int count = 0;
    char line[OUT_LINE_MAX];
    for (int index = 0; index < reg->count; index++) {
        const DriftDriver *driver = &reg->drivers[index];
        if (driver->total < min_total) {
            continue;
        }
        if (strcmp(car_class, "ALL") != 0 && strcmp(driver->car_class, car_class) != 0) {
            continue;
        }
        rows[count] = *driver;
        count++;
    }
    qsort(rows, (size_t)count, sizeof(DriftDriver), srch_rank_compare);
    snprintf(line, sizeof(line), "FILTER count=%d", count);
    out_push(out, line);
    for (int index = 0; index < count; index++) {
        snprintf(line, sizeof(line),
                 "ROW id=%s total=%" PRId64 " best=%" PRId64 " class=%s",
                 rows[index].id, rows[index].total, rows[index].best, rows[index].car_class);
        out_push(out, line);
    }
}

void srch_leaderboard(const Registry *reg, int64_t top_k, Output *out)
{
    DriftDriver rows[MAX_DRIVERS];
    int count = reg->count;
    int limit = 0;
    char line[OUT_LINE_MAX];
    if (reg->count > 0) {
        memcpy(rows, reg->drivers, sizeof(DriftDriver) * (size_t)reg->count);
    }
    qsort(rows, (size_t)count, sizeof(DriftDriver), srch_rank_compare);
    limit = (int)top_k;
    if (limit > count) {
        limit = count;
    }
    snprintf(line, sizeof(line), "LEADERBOARD count=%d", limit);
    out_push(out, line);
    for (int index = 0; index < limit; index++) {
        snprintf(line, sizeof(line), "RANK rank=%d id=%s total=%" PRId64 " best=%" PRId64,
                 index + 1, rows[index].id, rows[index].total, rows[index].best);
        out_push(out, line);
    }
}

int64_t srch_count_below(const Registry *reg, int64_t threshold)
{
    int64_t count = 0;
    for (int index = 0; index < reg->count; index++) {
        const DriftDriver *driver = &reg->drivers[index];
        if (driver->runs > 0 && driver->total < threshold) {
            count++;
        }
    }
    return count;
}
