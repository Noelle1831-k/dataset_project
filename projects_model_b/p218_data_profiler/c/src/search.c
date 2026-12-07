#include "common.h"

static const char *const FILTER_KEYS[] = {"group", "min_count", "max_missing_bp", "min_mean_x100"};
static const char *const RANK_KEYS[] = {"metric", "top"};

typedef struct {
    int64_t value;
    const char *ident;
} RankRow;

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

StatusCode srch_filter(Registry *registry, const LexLine *line, FILE *stream) {
    StatusCode status = lex_check_allowed(line, FILTER_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    const char *group_text = lex_get(line, "group");
    char group[P218_MAX_LABEL + 1];
    group[0] = '\0';
    if (group_text != NULL) {
        status = lex_label(group_text, group, sizeof(group));
        if (status != ST_OK) {
            return status;
        }
    }
    int64_t min_count = 0;
    int64_t max_missing = 10000;
    int64_t min_mean = -100000000000LL;
    if (lex_has(line, "min_count")) {
        status = lex_int(lex_get(line, "min_count"), "min_count", 0, 20000, &min_count);
        if (status != ST_OK) return status;
    }
    if (lex_has(line, "max_missing_bp")) {
        status = lex_int(lex_get(line, "max_missing_bp"), "max_missing_bp", 0, 10000, &max_missing);
        if (status != ST_OK) return status;
    }
    if (lex_has(line, "min_mean_x100")) {
        status = lex_int(lex_get(line, "min_mean_x100"), "min_mean_x100",
            -100000000000LL, 100000000000LL, &min_mean);
        if (status != ST_OK) return status;
    }
    int count = 0;
    Dataset **items = reg_sorted(registry, &count);
    int64_t matched = 0;
    for (int index = 0; index < count; ++index) {
        MetricStats stats;
        status = met_summarize(items[index], 0, &stats);
        if (status != ST_OK) {
            free(items);
            return status;
        }
        if (group[0] != '\0' && strcmp(items[index]->group, group) != 0) continue;
        if (stats.count < min_count || stats.missing_bp > max_missing) continue;
        if (stats.mean_x100 < min_mean) continue;
        fprintf(stream, "FILTER id=%s name=%s group=%s count=%" PRId64
            " missing_bp=%" PRId64 " mean_x100=%" PRId64 "\n",
            items[index]->ident, items[index]->name, items[index]->group,
            stats.count, stats.missing_bp, stats.mean_x100);
        matched += 1;
    }
    free(items);
    fprintf(stream, "OK FILTER matched=%" PRId64 "\n", matched);
    return ST_OK;
}

StatusCode srch_rank(Registry *registry, const LexLine *line, FILE *stream) {
    StatusCode status = lex_check_allowed(line, RANK_KEYS, 2);
    if (status != ST_OK) return status;
    const char *metric_text = lex_get(line, "metric");
    if (metric_text == NULL) return ST_BAD_ARG;
    char metric[32];
    size_t metric_length = strlen(metric_text);
    if (metric_length >= sizeof(metric)) return ST_BAD_ARG;
    for (size_t index = 0; index < metric_length; ++index) {
        metric[index] = (char)tolower((unsigned char)metric_text[index]);
    }
    metric[metric_length] = '\0';
    bool valid = strcmp(metric, "mean") == 0 || strcmp(metric, "median") == 0
        || strcmp(metric, "missing") == 0 || strcmp(metric, "range") == 0
        || strcmp(metric, "outliers") == 0;
    if (!valid) return ST_BAD_ARG;
    int64_t top = 3;
    if (lex_has(line, "top")) {
        status = lex_int(lex_get(line, "top"), "top", 1, 100, &top);
        if (status != ST_OK) return status;
    }
    int count = 0;
    Dataset **items = reg_sorted(registry, &count);
    RankRow *rows = NULL;
    if (count > 0) {
        rows = (RankRow *)malloc((size_t)count * sizeof(RankRow));
        if (rows == NULL) {
            free(items);
            return ST_LIMIT;
        }
    }
    for (int index = 0; index < count; ++index) {
        MetricStats stats;
        status = met_summarize(items[index], 0, &stats);
        if (status != ST_OK) {
            free(rows);
            free(items);
            return status;
        }
        rows[index].value = met_metric_value(&stats, metric);
        rows[index].ident = items[index]->ident;
    }
    if (count > 0) qsort(rows, (size_t)count, sizeof(RankRow), compare_rows);
    int chosen = count < (int)top ? count : (int)top;
    for (int index = 0; index < chosen; ++index) {
        fprintf(stream, "RANK pos=%d id=%s metric=%s value=%" PRId64 "\n",
            index + 1, rows[index].ident, metric, rows[index].value);
    }
    fprintf(stream, "OK RANK ranked=%d\n", chosen);
    free(rows);
    free(items);
    return ST_OK;
}
