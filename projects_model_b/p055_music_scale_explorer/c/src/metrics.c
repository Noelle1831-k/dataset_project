#include "common.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

void met_out_reset(Output *out) {
    out->count = 0;
}

void met_out_add(Output *out, const char *text) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    size_t length = strlen(text);
    if (length >= MAX_OUT_LEN) {
        length = MAX_OUT_LEN - 1;
    }
    memcpy(out->lines[out->count], text, length);
    out->lines[out->count][length] = '\0';
    out->count++;
}

void met_out_addf(Output *out, const char *format, ...) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    va_list args;
    va_start(args, format);
    vsnprintf(out->lines[out->count], MAX_OUT_LEN, format, args);
    va_end(args);
    out->count++;
}

int64_t met_average_bp(int64_t total, int64_t count) {
    if (count == 0) {
        return 0;
    }
    return (total * 10000) / count;
}

int64_t met_percentile(const int *values, int count, int percent) {
    if (count == 0) {
        return 0;
    }
    int index = ((count - 1) * percent) / 100;
    return values[index];
}

void met_report(const Registry *registry, char *buffer, size_t size) {
    if (registry->count == 0) {
        snprintf(buffer, size,
                 "OK REPORT count=0 total_rating=0 avg_bp=0 median=0 "
                 "p90=0 top=- unique_min=0 unique_max=0");
        return;
    }
    int ratings[MAX_SCALES];
    int64_t total = 0;
    int64_t unique_min = 1000;
    int64_t unique_max = 0;
    for (int index = 0; index < registry->count; index++) {
        ratings[index] = registry->items[index].rating;
        total += registry->items[index].rating;
        int64_t unique = dom_unique_count(&registry->items[index]);
        if (unique < unique_min) {
            unique_min = unique;
        }
        if (unique > unique_max) {
            unique_max = unique;
        }
    }
    qsort(ratings, (size_t)registry->count, sizeof(int), compare_ints);
    int count = registry->count;
    int median = ratings[count / 2];
    int p90 = (int)met_percentile(ratings, count, 90);
    const Scale *leader = srch_top(registry);
    snprintf(buffer, size,
             "OK REPORT count=%" PRId64 " total_rating=%" PRId64
             " avg_bp=%" PRId64 " median=%" PRId64 " p90=%" PRId64
             " top=%s unique_min=%" PRId64 " unique_max=%" PRId64,
             (int64_t)count, total, met_average_bp(total, count),
             (int64_t)median, (int64_t)p90,
             leader == NULL ? "-" : leader->id, unique_min, unique_max);
}

void met_filter_row(const Scale *scale, char *buffer, size_t size) {
    snprintf(buffer, size,
             "ITEM id=%s name=%s root=%d rating=%d degrees=%d span=%d",
             scale->id, scale->name, scale->root, scale->rating,
             dom_degrees(scale), dom_span(scale));
}

void met_scale_line(const Scale *scale, char *buffer, size_t size) {
    char pattern[MAX_TOKEN_LEN];
    char pitches[MAX_TOKEN_LEN];
    dom_pattern_text(scale, pattern, sizeof(pattern));
    dom_pitches_text(scale, pitches, sizeof(pitches));
    snprintf(buffer, size,
             "OK SCALE id=%s name=%s root=%d rating=%d degrees=%d "
             "span=%d unique=%d pattern=%s pitches=%s",
             scale->id, scale->name, scale->root, scale->rating,
             dom_degrees(scale), dom_span(scale), dom_unique_count(scale),
             pattern, pitches);
}
