#include "common.h"

static void copy_upper(char *target, const char *source, size_t cap) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < cap) {
        target[index] = (char)toupper((unsigned char)source[index]);
        ++index;
    }
    target[index] = '\0';
}

StatusCode dom_make(Series *series, const char *id, const char *metric, i64 baseline, i64 threshold, const char *mode) {
    if (id == NULL || metric == NULL || threshold < 1 || strlen(id) >= ID_CAP || strlen(metric) >= ID_CAP) {
        return ST_BAD_ARG;
    }
    memset(series, 0, sizeof(*series));
    snprintf(series->id, ID_CAP, "%s", id);
    snprintf(series->metric, ID_CAP, "%s", metric);
    series->baseline = baseline;
    series->threshold = threshold;
    snprintf(series->mode, MODE_CAP, "%s", mode);
    return ST_OK;
}

StatusCode dom_parse_mode(const char *token, char *mode) {
    copy_upper(mode, token, MODE_CAP);
    if (strcmp(mode, "BOTH") != 0 && strcmp(mode, "HIGH") != 0 && strcmp(mode, "LOW") != 0) return ST_BAD_ARG;
    return ST_OK;
}

i64 dom_deviation(i64 value, i64 baseline, const char *mode) {
    i64 delta = value - baseline;
    if (strcmp(mode, "HIGH") == 0) return delta > 0 ? delta : 0;
    if (strcmp(mode, "LOW") == 0) return delta < 0 ? -delta : 0;
    return delta < 0 ? -delta : delta;
}

i64 dom_score(i64 value, i64 baseline, i64 threshold, const char *mode) {
    i64 raw = dom_deviation(value, baseline, mode) * 10000LL;
    i64 score = raw / threshold;
    return score > 10000LL ? 10000LL : score;
}

const char *dom_status(i64 score) {
    return score >= 10000LL ? "ALERT" : "NORMAL";
}

StatusCode dom_absorb(Series *series, i64 value, i64 *score) {
    if (series->len == series->cap) {
        size_t next = series->cap == 0 ? 4 : series->cap * 2;
        i64 *grown = realloc(series->values, next * sizeof(i64));
        if (grown == NULL) return ST_BAD_ARG;
        series->values = grown;
        series->cap = next;
    }
    series->values[series->len++] = value;
    series->total += value;
    series->latest = value;
    if (series->len == 1) {
        series->low = value;
        series->high = value;
    } else {
        if (value < series->low) series->low = value;
        if (value > series->high) series->high = value;
    }
    series->score = dom_score(value, series->baseline, series->threshold, series->mode);
    if (series->score >= 10000LL) ++series->alerts;
    *score = series->score;
    return ST_OK;
}

StatusCode dom_clone(Series *dst, const Series *src) {
    memset(dst, 0, sizeof(*dst));
    dst->baseline = src->baseline;
    dst->threshold = src->threshold;
    dst->alerts = src->alerts;
    dst->total = src->total;
    dst->low = src->low;
    dst->high = src->high;
    dst->latest = src->latest;
    dst->score = src->score;
    snprintf(dst->id, ID_CAP, "%s", src->id);
    snprintf(dst->metric, ID_CAP, "%s", src->metric);
    snprintf(dst->mode, MODE_CAP, "%s", src->mode);
    if (src->len > 0) {
        dst->values = malloc(src->len * sizeof(i64));
        if (dst->values == NULL) return ST_BAD_ARG;
        memcpy(dst->values, src->values, src->len * sizeof(i64));
        dst->len = src->len;
        dst->cap = src->len;
    }
    return ST_OK;
}

void dom_clear(Series *series) {
    free(series->values);
    series->values = NULL;
    series->len = 0;
    series->cap = 0;
}
