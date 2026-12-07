#include "common.h"

void txt_init(Lines *lines) {
    lines->items = NULL;
    lines->count = 0;
    lines->capacity = 0;
}

bool txt_add(Lines *lines, const char *text) {
    if (lines->count == lines->capacity) {
        int next = lines->capacity == 0 ? 8 : lines->capacity * 2;
        char **grown = (char **)realloc(lines->items,
                                        sizeof(char *) * (size_t)next);
        if (grown == NULL) {
            return false;
        }
        lines->items = grown;
        lines->capacity = next;
    }
    size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) {
        return false;
    }
    memcpy(copy, text, length + 1);
    lines->items[lines->count++] = copy;
    return true;
}

void txt_free(Lines *lines) {
    for (int index = 0; index < lines->count; ++index) {
        free(lines->items[index]);
    }
    free(lines->items);
    lines->items = NULL;
    lines->count = 0;
    lines->capacity = 0;
}

static int met_compare_i64(const void *left, const void *right) {
    i64 a = *(const i64 *)left;
    i64 b = *(const i64 *)right;
    return (a > b) - (a < b);
}

i64 met_mean_floor(const i64 *values, int count) {
    if (count <= 0) {
        return 0;
    }
    i64 total = 0;
    for (int index = 0; index < count; ++index) {
        total += values[index];
    }
    return total / count;
}

i64 met_median_floor(const i64 *values, int count) {
    if (count <= 0) {
        return 0;
    }
    i64 *ordered = (i64 *)malloc(sizeof(i64) * (size_t)count);
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, sizeof(i64) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(i64), met_compare_i64);
    int middle = (count - 1) / 2;
    i64 result = (count % 2 == 1)
                     ? ordered[middle]
                     : (ordered[middle] + ordered[middle + 1]) / 2;
    free(ordered);
    return result;
}

i64 met_percentile_nearest(const i64 *values, int count, int percent) {
    if (count <= 0) {
        return 0;
    }
    i64 *ordered = (i64 *)malloc(sizeof(i64) * (size_t)count);
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, sizeof(i64) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(i64), met_compare_i64);
    int index = ((count - 1) * percent) / 100;
    i64 result = ordered[index];
    free(ordered);
    return result;
}

i64 met_outlier_count(const i64 *values, int count) {
    if (count < 4) {
        return 0;
    }
    i64 *ordered = (i64 *)malloc(sizeof(i64) * (size_t)count);
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, sizeof(i64) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(i64), met_compare_i64);
    i64 q1 = ordered[(count - 1) / 4];
    i64 q3 = ordered[(3 * (count - 1)) / 4];
    i64 spread = q3 - q1;
    i64 low_fence = q1 - (3 * spread) / 2;
    i64 high_fence = q3 + (3 * spread) / 2;
    i64 total = 0;
    for (int index = 0; index < count; ++index) {
        if (ordered[index] < low_fence || ordered[index] > high_fence) {
            total += 1;
        }
    }
    free(ordered);
    return total;
}

void met_summary_lines(const Reaction *items, int count, i64 total_runs,
                       Lines *out) {
    i64 *scores = NULL;
    i64 *yields = NULL;
    if (count > 0) {
        scores = (i64 *)malloc(sizeof(i64) * (size_t)count);
        yields = (i64 *)malloc(sizeof(i64) * (size_t)count);
        if (scores == NULL || yields == NULL) {
            free(scores);
            free(yields);
            return;
        }
        for (int index = 0; index < count; ++index) {
            scores[index] = items[index].score;
            yields[index] = items[index].last_yield;
        }
    }
    char buffer[512];
    snprintf(buffer, sizeof(buffer),
             "SUMMARY count=%d runs=%" PRId64 " avg_yield=%" PRId64
             " avg_score=%" PRId64,
             count, total_runs, met_mean_floor(yields, count),
             met_mean_floor(scores, count));
    txt_add(out, buffer);
    free(scores);
    free(yields);
}

void met_stats_lines(const Reaction *items, int count, Lines *out) {
    i64 *scores = NULL;
    i64 low = 0;
    i64 high = 0;
    if (count > 0) {
        scores = (i64 *)malloc(sizeof(i64) * (size_t)count);
        if (scores == NULL) {
            return;
        }
        for (int index = 0; index < count; ++index) {
            scores[index] = items[index].score;
        }
        low = scores[0];
        high = scores[0];
        for (int index = 1; index < count; ++index) {
            if (scores[index] < low) {
                low = scores[index];
            }
            if (scores[index] > high) {
                high = scores[index];
            }
        }
    }
    char buffer[512];
    snprintf(buffer, sizeof(buffer),
             "STATS n=%d min=%" PRId64 " max=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " outliers=%" PRId64,
             count, low, high, met_mean_floor(scores, count),
             met_median_floor(scores, count),
             met_percentile_nearest(scores, count, 90),
             met_outlier_count(scores, count));
    txt_add(out, buffer);
    free(scores);
}

void met_top_lines(const Reaction *items, int count, int k, Lines *out) {
    Ranked *ranked = NULL;
    int shown = srch_top_k(items, count, k, &ranked);
    if (shown < 0) {
        return;
    }
    char buffer[512];
    for (int index = 0; index < shown; ++index) {
        const Reaction *item = &ranked[index].item;
        snprintf(buffer, sizeof(buffer),
                 "TOP rank=%d id=%s score=%" PRId64 " yield=%" PRId64
                 " runs=%d",
                 ranked[index].position, item->ident, item->score,
                 item->last_yield, item->runs);
        txt_add(out, buffer);
    }
    snprintf(buffer, sizeof(buffer), "TOP shown=%d total=%d", shown, count);
    txt_add(out, buffer);
    free(ranked);
}

void met_range_lines(const Reaction *items, int count, i64 low, i64 high,
                     Lines *out) {
    Reaction *matches = NULL;
    int found = srch_filter_range(items, count, low, high, &matches);
    if (found < 0) {
        return;
    }
    char buffer[512];
    for (int index = 0; index < found; ++index) {
        snprintf(buffer, sizeof(buffer),
                 "MATCH rank=%d id=%s score=%" PRId64 " yield=%" PRId64,
                 index + 1, matches[index].ident, matches[index].score,
                 matches[index].last_yield);
        txt_add(out, buffer);
    }
    snprintf(buffer, sizeof(buffer), "RANGE matches=%d total=%d", found,
             count);
    txt_add(out, buffer);
    free(matches);
}
