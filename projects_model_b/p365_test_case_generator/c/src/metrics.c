#include "common.h"

void lb_init(LineBuf *buf) {
    buf->items = NULL;
    buf->count = 0;
    buf->cap = 0;
}

bool lb_add(LineBuf *buf, const char *fmt, ...) {
    char text[1024];
    va_list args;
    va_start(args, fmt);
    int written = vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    if (written < 0) return false;
    if (buf->count == buf->cap) {
        size_t next = buf->cap == 0 ? 4 : buf->cap * 2;
        char **items = (char **)realloc(buf->items, next * sizeof(char *));
        if (items == NULL) return false;
        buf->items = items;
        buf->cap = next;
    }
    size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) return false;
    memcpy(copy, text, length + 1);
    buf->items[buf->count++] = copy;
    return true;
}

void lb_print(const LineBuf *buf) {
    for (size_t index = 0; index < buf->count; ++index) printf("%s\n", buf->items[index]);
}

void lb_free(LineBuf *buf) {
    for (size_t index = 0; index < buf->count; ++index) free(buf->items[index]);
    free(buf->items);
    lb_init(buf);
}

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

static int compare_suite_id(const void *left, const void *right) {
    const Suite *a = (const Suite *)left;
    const Suite *b = (const Suite *)right;
    return strcmp(a->sid, b->sid);
}

StatusCode met_report(const Registry *reg, LineBuf *out) {
    if (reg_count(reg) == 0) {
        lb_add(out, "REPORT count=0 cases=0 mean_cov=0 median_cov=0 p90_cov=0 outliers=0");
        return ST_OK;
    }
    int64_t *values = (int64_t *)malloc(reg_count(reg) * sizeof(int64_t));
    Suite *flagged = (Suite *)malloc(reg_count(reg) * sizeof(Suite));
    if (values == NULL || flagged == NULL) {
        free(values); free(flagged); return ST_BAD_ARG;
    }
    int64_t total_cov = 0;
    for (size_t index = 0; index < reg_count(reg); ++index) {
        values[index] = reg->rows[index].coverage;
        total_cov += reg->rows[index].coverage;
    }
    qsort(values, reg_count(reg), sizeof(int64_t), compare_i64);
    int64_t mean_cov = total_cov / (int64_t)reg_count(reg);
    int64_t median_cov = values[(reg_count(reg) - 1) / 2];
    int64_t p90_cov = values[(9 * (reg_count(reg) - 1)) / 10];
    size_t flagged_count = 0;
    for (size_t index = 0; index < reg_count(reg); ++index) {
        const Suite *row = &reg->rows[index];
        if (row->coverage < mean_cov - 1500 || row->coverage > mean_cov + 1500) {
            flagged[flagged_count++] = dom_clone_row(row);
        }
    }
    qsort(flagged, flagged_count, sizeof(Suite), compare_suite_id);
    lb_add(out, "REPORT count=%zu cases=%" PRId64 " mean_cov=%" PRId64
           " median_cov=%" PRId64 " p90_cov=%" PRId64 " outliers=%zu",
           reg_count(reg), reg_total_cases(reg), mean_cov, median_cov, p90_cov, flagged_count);
    for (size_t index = 0; index < flagged_count; ++index) {
        lb_add(out, "FLAG %s coverage=%" PRId64, flagged[index].sid, flagged[index].coverage);
    }
    free(values);
    free(flagged);
    return ST_OK;
}
