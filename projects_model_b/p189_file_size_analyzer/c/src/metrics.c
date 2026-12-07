#include "common.h"

void out_init(OutLines *out) {
    out->items = NULL;
    out->len = 0;
    out->cap = 0;
}

void out_free(OutLines *out) {
    for (size_t i = 0; i < out->len; ++i) free(out->items[i]);
    free(out->items);
    out->items = NULL;
    out->len = 0;
    out->cap = 0;
}

StatusCode out_pushf(OutLines *out, const char *format, ...) {
    char buffer[512];
    va_list args;
    va_start(args, format);
    int written = vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    if (written < 0) return ST_INTERNAL;
    if (out->len == out->cap) {
        size_t next = out->cap == 0 ? 16 : out->cap * 2;
        char **grown = (char **)realloc(out->items, next * sizeof(char *));
        if (grown == NULL) return ST_INTERNAL;
        out->items = grown;
        out->cap = next;
    }
    size_t len = strlen(buffer);
    char *copy = (char *)malloc(len + 1);
    if (copy == NULL) return ST_INTERNAL;
    memcpy(copy, buffer, len + 1);
    out->items[out->len++] = copy;
    return ST_OK;
}

static int compare_sizes(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

Stats met_summarize(const Record *records, size_t count) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    stats.count = (int64_t)count;
    if (count == 0) return stats;
    int64_t *sizes = (int64_t *)malloc(count * sizeof(int64_t));
    if (sizes == NULL) return stats;
    for (size_t i = 0; i < count; ++i) {
        sizes[i] = records[i].size;
        stats.total += records[i].size;
    }
    qsort(sizes, count, sizeof(int64_t), compare_sizes);
    stats.mean = stats.total / stats.count;
    size_t middle = count / 2;
    if (count % 2 == 1) stats.median = sizes[middle];
    else stats.median = (sizes[middle - 1] + sizes[middle]) / 2;
    size_t index = (size_t)((9 * stats.count + 9) / 10 - 1);
    stats.p90 = sizes[index];
    stats.maximum = sizes[count - 1];
    free(sizes);
    return stats;
}

StatusCode met_report_line(const Record *records, size_t count,
                           char *buffer, size_t cap) {
    Stats stats = met_summarize(records, count);
    int written = snprintf(buffer, cap,
        "REPORT count=%" PRId64 " total=%" PRId64 " mean=%" PRId64
        " median=%" PRId64 " p90=%" PRId64 " max=%" PRId64,
        stats.count, stats.total, stats.mean, stats.median,
        stats.p90, stats.maximum);
    return written < 0 ? ST_INTERNAL : ST_OK;
}

StatusCode met_push_filter(OutLines *out, const Record *rows, size_t count) {
    StatusCode status = out_pushf(out, "FILTER count=%zu", count);
    if (status != ST_OK) return status;
    char description[256];
    for (size_t i = 0; i < count; ++i) {
        dom_describe(&rows[i], description, sizeof(description));
        status = out_pushf(out, "ROW %s", description);
        if (status != ST_OK) return status;
    }
    return ST_OK;
}

StatusCode met_push_leaderboard(OutLines *out, const Record *rows, size_t count) {
    StatusCode status = out_pushf(out, "LEADERBOARD count=%zu", count);
    if (status != ST_OK) return status;
    char description[256];
    for (size_t i = 0; i < count; ++i) {
        dom_describe(&rows[i], description, sizeof(description));
        status = out_pushf(out, "RANK=%zu %s", i + 1, description);
        if (status != ST_OK) return status;
    }
    return ST_OK;
}
