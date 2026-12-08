#include "common.h"

int64_t srch_signed_div(int64_t numerator, int64_t denominator) {
    if (denominator <= 0) { return 0; }
    int64_t magnitude = (numerator < 0 ? -numerator : numerator) / denominator;
    return numerator >= 0 ? magnitude : -magnitude;
}

int srch_metric(const Series *series, const char *metric, MetricValue *result) {
    result->eligible = false;
    result->value = 0;
    int count = series->npoints;
    if (strcmp(metric, "growth") == 0) {
        if (count < 2) { return 0; }
        result->value = series->points[count - 1].value - series->points[0].value;
        result->eligible = true;
        return 1;
    }
    if (strcmp(metric, "volatility") == 0) {
        if (count < 2) { return 0; }
        int64_t minimum = series->points[0].value;
        int64_t maximum = minimum;
        for (int index = 1; index < count; index += 1) {
            int64_t value = series->points[index].value;
            if (value < minimum) { minimum = value; }
            if (value > maximum) { maximum = value; }
        }
        result->value = maximum - minimum;
        result->eligible = true;
        return 1;
    }
    if (strcmp(metric, "mean") == 0) {
        if (count < 1) { return 0; }
        int64_t total = 0;
        for (int index = 0; index < count; index += 1) {
            total += series->points[index].value;
        }
        result->value = srch_signed_div(total, (int64_t)count);
        result->eligible = true;
        return 1;
    }
    return 0;
}

static int ranked_compare(const void *left_ptr, const void *right_ptr) {
    const Ranked *left = (const Ranked *)left_ptr;
    const Ranked *right = (const Ranked *)right_ptr;
    if (left->value < right->value) { return 1; }
    if (left->value > right->value) { return -1; }
    return strcmp(left->series->id, right->series->id);
}

int srch_rank(Registry *registry, const char *metric, int64_t topk,
              Ranked *rows, int capacity) {
    int count = 0;
    for (int index = 0; index < reg_count(registry); index += 1) {
        MetricValue metric_value;
        Series *series = reg_at(registry, index);
        if (!srch_metric(series, metric, &metric_value)) { continue; }
        if (count >= capacity) { break; }
        rows[count].series = series;
        rows[count].value = metric_value.value;
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(Ranked), ranked_compare);
    if (topk < (int64_t)count) { count = (int)topk; }
    return count;
}

void srch_render(const Ranked *rows, int count, const char *metric,
                 char *out, size_t cap) {
    size_t used = 0;
    used += (size_t)snprintf(out, cap, "OK RANK metric=%s n=%d", metric, count);
    int position = 1;
    for (int index = 0; index < count && used < cap; index += 1) {
        used += (size_t)snprintf(out + used, cap - used,
            "\nRANK pos=%d id=%s value=%" PRId64 " points=%d",
            position, rows[index].series->id, rows[index].value,
            rows[index].series->npoints);
        position += 1;
    }
}

int srch_select(Registry *registry, int64_t min_points, Ranked *rows, int cap) {
    int count = 0;
    int64_t floor = min_points > 0 ? min_points : 0;
    for (int index = 0; index < reg_count(registry) && count < cap; index += 1) {
        Series *series = reg_at(registry, index);
        if ((int64_t)series->npoints < floor) { continue; }
        rows[count].series = series;
        rows[count].value = (int64_t)series->npoints;
        count += 1;
    }
    return count;
}
