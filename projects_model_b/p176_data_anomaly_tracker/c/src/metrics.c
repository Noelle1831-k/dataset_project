#include "common.h"

i64 met_signed_divide(i64 total, i64 count) {
    if (count <= 0) return 0;
    i64 magnitude = (total < 0 ? -total : total) / count;
    return total < 0 ? -magnitude : magnitude;
}

static int compare_i64(const void *left_ptr, const void *right_ptr) {
    i64 left = *(const i64 *)left_ptr;
    i64 right = *(const i64 *)right_ptr;
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

static i64 lower_median(const Series *series) {
    if (series->len == 0) return 0;
    i64 *copy = malloc(series->len * sizeof(i64));
    if (copy == NULL) return 0;
    memcpy(copy, series->values, series->len * sizeof(i64));
    qsort(copy, series->len, sizeof(i64), compare_i64);
    size_t middle = series->len / 2;
    i64 result = copy[middle];
    if (series->len % 2 == 0) result = met_signed_divide(copy[middle - 1] + copy[middle], 2);
    free(copy);
    return result;
}

StatusCode met_report(Registry *registry, const Tokens *tokens, Output *output) {
    Params params;
    StatusCode status = lex_collect(tokens, &params);
    if (status != ST_OK) return status;
    const char *id = lex_param(&params, "id");
    if (params.count != 1 || id == NULL || !lex_valid_name(id)) return ST_BAD_ARG;
    Series *series = reg_get(registry, id);
    if (series == NULL) return ST_NOT_FOUND;
    if (series->len == 0) return ST_EMPTY;
    i64 mean = met_signed_divide(series->total, (i64)series->len);
    i64 median = lower_median(series);
    char line[LINE_CAP];
    snprintf(line, sizeof(line),
             "REPORT id=%s metric=%s samples=%zu alerts=%" PRId64 " min=%" PRId64 " max=%" PRId64
             " mean=%" PRId64 " median=%" PRId64 " latest=%" PRId64 " score=%" PRId64 " status=%s",
             series->id, series->metric, series->len, series->alerts, series->low, series->high,
             mean, median, series->latest, series->score, dom_status(series->score));
    out_push(output, line);
    return ST_OK;
}
