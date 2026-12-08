#include "common.h"

#include <stdarg.h>

static void append_format(char *out, size_t size, size_t *used, const char *format, ...) {
    if (*used + 1 >= size) {
        return;
    }
    va_list args;
    va_start(args, format);
    int written = vsnprintf(out + *used, size - *used, format, args);
    va_end(args);
    if (written < 0) {
        return;
    }
    if ((size_t)written >= size - *used) {
        *used = size - 1;
        return;
    }
    *used += (size_t)written;
}

i64 met_mean(const i64 *values, int count) {
    if (count <= 0) {
        return 0;
    }
    i64 total = 0;
    for (int i = 0; i < count; i++) {
        total += values[i];
    }
    return total / count;
}

static int compare_values(const void *left, const void *right) {
    i64 a = *(const i64 *)left;
    i64 b = *(const i64 *)right;
    if (a != b) {
        return a < b ? -1 : 1;
    }
    return 0;
}

i64 met_median(const i64 *values, int count) {
    if (count <= 0) {
        return 0;
    }
    i64 ordered[GM_MAX_ENTITIES];
    memcpy(ordered, values, (size_t)count * sizeof(i64));
    qsort(ordered, (size_t)count, sizeof(i64), compare_values);
    if (count % 2 == 1) {
        return ordered[count / 2];
    }
    return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

i64 met_percentile(const i64 *values, int count, i64 pct) {
    if (count <= 0) {
        return 0;
    }
    i64 ordered[GM_MAX_ENTITIES];
    memcpy(ordered, values, (size_t)count * sizeof(i64));
    qsort(ordered, (size_t)count, sizeof(i64), compare_values);
    i64 index = (pct * (i64)(count - 1)) / 100;
    return ordered[index];
}

void met_render_rows(const Gradient **rows, int count, char *out, size_t size) {
    size_t used = 0;
    out[0] = '\0';
    append_format(out, size, &used, "OK FILTER count=%d", count);
    for (int i = 0; i < count; i++) {
        char line[160];
        dom_describe(rows[i], line, sizeof(line));
        append_format(out, size, &used, "\nROW %s", line);
    }
}

void met_render_stats(const Gradient **rows, int count, char *out, size_t size) {
    i64 stops[GM_MAX_ENTITIES];
    i64 opacity[GM_MAX_ENTITIES];
    i64 total = 0;
    for (int i = 0; i < count; i++) {
        stops[i] = rows[i]->stop_count;
        opacity[i] = rows[i]->opacity;
        total += stops[i];
    }
    snprintf(out, size,
             "OK STATS count=%d stops_total=%" PRId64 " stops_mean=%" PRId64
             " stops_median=%" PRId64 " stops_p90=%" PRId64 " opacity_mean=%" PRId64,
             count, total, met_mean(stops, count), met_median(stops, count),
             met_percentile(stops, count, 90), met_mean(opacity, count));
}
