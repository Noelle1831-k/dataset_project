#include "common.h"

static int compare_i64(const void *left_ptr, const void *right_ptr) {
    i64 left = *(const i64 *)left_ptr;
    i64 right = *(const i64 *)right_ptr;
    return left < right ? -1 : left > right ? 1 : 0;
}

StatusCode met_build(Registry *reg, Report *out) {
    if (reg->calc_count == 0) return ST_EMPTY;
    i64 values[MAX_CALCS];
    i64 total = 0;
    for (int index = 0; index < reg->calc_count; ++index) {
        values[index] = reg->calculations[index].value;
        total += values[index];
    }
    qsort(values, (size_t)reg->calc_count, sizeof(i64), compare_i64);
    i64 count = reg->calc_count;
    i64 mean = 0;
    if (dom_div(total, count, &mean) != ST_OK) return ST_MATH;
    i64 median = 0;
    int middle = reg->calc_count / 2;
    if (reg->calc_count % 2 == 1) {
        median = values[middle];
    } else {
        i64 pair = values[middle - 1] + values[middle];
        if (dom_div(pair, 2, &median) != ST_OK) return ST_MATH;
    }
    out->count = count;
    out->mean = mean;
    out->median = median;
    out->minimum = values[0];
    out->maximum = values[reg->calc_count - 1];
    out->spread = out->maximum - out->minimum;
    return ST_OK;
}

void met_render(const Report *report, char *out) {
    snprintf(out, MAX_EXPR,
             "OK REPORT count=%" PRId64 " mean=%" PRId64 " median=%" PRId64
             " min=%" PRId64 " max=%" PRId64 " spread=%" PRId64,
             report->count, report->mean, report->median,
             report->minimum, report->maximum, report->spread);
}
