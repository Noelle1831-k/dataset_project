#include "common.h"

static char g_sort_order[8];

static bool filter_key_allowed(const char *key) {
    return strcmp(key, "metric") == 0 || strcmp(key, "status") == 0 || strcmp(key, "min_score") == 0 ||
           strcmp(key, "sort") == 0 || strcmp(key, "limit") == 0;
}

static int compare_rows(const void *left_ptr, const void *right_ptr) {
    const Series *left = *(const Series *const *)left_ptr;
    const Series *right = *(const Series *const *)right_ptr;
    i64 primary = 0;
    if (strcmp(g_sort_order, "samples") == 0) primary = (i64)right->len - (i64)left->len;
    else if (strcmp(g_sort_order, "alerts") == 0) primary = right->alerts - left->alerts;
    else if (strcmp(g_sort_order, "score") == 0) primary = right->score - left->score;
    if (primary < 0) return -1;
    if (primary > 0) return 1;
    return strcmp(left->id, right->id);
}

static bool row_matches(const Series *series, const char *metric, const char *status, i64 min_score) {
    if (metric != NULL && strcmp(series->metric, metric) != 0) return false;
    if (status[0] != '\0' && strcmp(dom_status(series->score), status) != 0) return false;
    return series->score >= min_score;
}

StatusCode srch_filter(Registry *registry, const Tokens *tokens, Output *output) {
    Params params;
    StatusCode status = lex_collect(tokens, &params);
    if (status != ST_OK) return status;
    for (int index = 0; index < params.count; ++index) {
        if (!filter_key_allowed(params.items[index].key)) return ST_BAD_ARG;
    }
    const char *metric = lex_param(&params, "metric");
    char status_token[16] = "";
    const char *raw_status = lex_param(&params, "status");
    if (raw_status != NULL) {
        size_t index = 0;
        while (raw_status[index] != '\0' && index + 1 < sizeof(status_token)) {
            status_token[index] = (char)toupper((unsigned char)raw_status[index]);
            ++index;
        }
        status_token[index] = '\0';
        if (strcmp(status_token, "ALERT") != 0 && strcmp(status_token, "NORMAL") != 0) return ST_BAD_ARG;
    }
    i64 min_score = 0;
    const char *raw_score = lex_param(&params, "min_score");
    status = lex_parse_int(raw_score == NULL ? "0" : raw_score, 0, 10000, &min_score);
    if (status != ST_OK) return status;
    const char *raw_sort = lex_param(&params, "sort");
    snprintf(g_sort_order, sizeof(g_sort_order), "%s", raw_sort == NULL ? "score" : raw_sort);
    for (size_t index = 0; g_sort_order[index] != '\0'; ++index) {
        g_sort_order[index] = (char)tolower((unsigned char)g_sort_order[index]);
    }
    if (strcmp(g_sort_order, "score") != 0 && strcmp(g_sort_order, "id") != 0 &&
        strcmp(g_sort_order, "samples") != 0 && strcmp(g_sort_order, "alerts") != 0) return ST_BAD_ARG;
    i64 limit = 0;
    const char *raw_limit = lex_param(&params, "limit");
    status = lex_parse_int(raw_limit == NULL ? "10" : raw_limit, 1, 100, &limit);
    if (status != ST_OK) return status;
    size_t size = reg_size(registry);
    const Series **rows = malloc((size + 1) * sizeof(*rows));
    if (rows == NULL) return ST_BAD_ARG;
    size_t count = 0;
    for (size_t index = 0; index < size; ++index) {
        Series *series = &registry->items[index];
        if (row_matches(series, metric, status_token, min_score)) rows[count++] = series;
    }
    qsort(rows, count, sizeof(*rows), compare_rows);
    size_t selected = count < (size_t)limit ? count : (size_t)limit;
    char line[LINE_CAP];
    snprintf(line, sizeof(line), "FILTER count=%zu", selected);
    out_push(output, line);
    for (size_t index = 0; index < selected; ++index) {
        const Series *series = rows[index];
        snprintf(line, sizeof(line),
                 "ROW id=%s metric=%s status=%s score=%" PRId64 " samples=%zu alerts=%" PRId64,
                 series->id, series->metric, dom_status(series->score), series->score, series->len, series->alerts);
        out_push(output, line);
    }
    free(rows);
    return ST_OK;
}
