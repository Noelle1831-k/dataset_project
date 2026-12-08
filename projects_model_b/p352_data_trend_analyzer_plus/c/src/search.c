#include "common.h"

enum SortMode { SORT_ID = 0, SORT_MEAN = 1, SORT_LATEST = 2, SORT_TREND = 3 };
static int srch_mode = SORT_ID;

static const char *FLT_ALLOWED[] = {"min", "max", "sort", "top", NULL};
static const char *FLT_REQUIRED[] = {"min", "max", NULL};

static int compare_rows(const void *left_ptr, const void *right_ptr) {
    const Series *left = *(const Series *const *)left_ptr;
    const Series *right = *(const Series *const *)right_ptr;
    if (srch_mode != SORT_ID) {
        int64_t left_value = met_mean(left);
        int64_t right_value = met_mean(right);
        if (srch_mode == SORT_LATEST) {
            left_value = met_latest(left);
            right_value = met_latest(right);
        } else if (srch_mode == SORT_TREND) {
            left_value = met_trend(left);
            right_value = met_trend(right);
        }
        if (left_value < right_value) {
            return -1;
        }
        if (left_value > right_value) {
            return 1;
        }
    }
    return strcmp(left->id, right->id);
}

StatusCode srch_filter(const Registry *registry, const ParsedLine *line,
                       Output *out) {
    StatusCode status = lex_require(line, FLT_ALLOWED, FLT_REQUIRED);
    const char *sort_text;
    const Series *selected[MAX_SERIES];
    size_t selected_count = 0;
    size_t limit = MAX_SERIES;
    size_t index;
    int64_t low = 0;
    int64_t high = 0;
    if (status != ST_OK) {
        return status;
    }
    status = lex_value(lex_get(line, "min"), &low);
    if (status != ST_OK) {
        return status;
    }
    status = lex_value(lex_get(line, "max"), &high);
    if (status != ST_OK) {
        return status;
    }
    if (low > high) {
        return ST_RANGE;
    }
    sort_text = lex_get(line, "sort");
    if (sort_text != NULL) {
        char mode[8];
        size_t pos = 0;
        while (sort_text[pos] != '\0' && pos + 1 < sizeof(mode)) {
            mode[pos] = (char)tolower((unsigned char)sort_text[pos]);
            pos += 1;
        }
        mode[pos] = '\0';
        if (sort_text[pos] != '\0') {
            return ST_BAD_ARG;
        }
        if (strcmp(mode, "id") == 0) {
            srch_mode = SORT_ID;
        } else if (strcmp(mode, "mean") == 0) {
            srch_mode = SORT_MEAN;
        } else if (strcmp(mode, "latest") == 0) {
            srch_mode = SORT_LATEST;
        } else if (strcmp(mode, "trend") == 0) {
            srch_mode = SORT_TREND;
        } else {
            return ST_BAD_ARG;
        }
    } else {
        srch_mode = SORT_ID;
    }
    if (lex_get(line, "top") != NULL) {
        int top = 0;
        status = lex_top(lex_get(line, "top"), &top);
        if (status != ST_OK) {
            return status;
        }
        limit = (size_t)top;
    }
    for (index = 0; index < registry->count; ++index) {
        const Series *series = &registry->items[index];
        if (series->n == 0) {
            continue;
        }
        if (low <= met_mean(series) && met_mean(series) <= high) {
            selected[selected_count] = series;
            selected_count += 1;
        }
    }
    qsort(selected, selected_count, sizeof(selected[0]), compare_rows);
    if (selected_count > limit) {
        selected_count = limit;
    }
    dom_out_add(out, "RESULT count=%d total=%lld", (int)selected_count,
                (long long)reg_total_points(registry));
    for (index = 0; index < selected_count; ++index) {
        met_write_row(out, selected[index]);
    }
    return ST_OK;
}
