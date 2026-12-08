#include "common.h"

static const char *const FILTER_KEYS[] = {"kind", "min_cov", "max_cases", "order", "limit"};
static const char *const RANK_KEYS[] = {"metric", "limit"};

int64_t srch_score(const Suite *row, const char *metric) {
    if (strcmp(metric, "coverage") == 0) return row->coverage;
    if (strcmp(metric, "cases") == 0) return row->cases;
    return ((10000 - row->coverage) * row->cases) / 1000;
}

static bool row_before(const Suite *left, const Suite *right, int mode) {
    if (mode == 0) return strcmp(left->sid, right->sid) < 0;
    int64_t primary = 0;
    if (mode == 1) primary = left->cases - right->cases;
    if (mode == 2) primary = left->coverage - right->coverage;
    if (mode == 3) primary = right->cases - left->cases;
    if (mode == 4) primary = right->coverage - left->coverage;
    if (primary != 0) return primary < 0;
    return strcmp(left->sid, right->sid) < 0;
}

static void insertion_sort(Suite *rows, size_t count, int mode) {
    for (size_t index = 1; index < count; ++index) {
        Suite key = rows[index];
        size_t position = index;
        while (position > 0 && row_before(&key, &rows[position - 1], mode)) {
            rows[position] = rows[position - 1];
            position--;
        }
        rows[position] = key;
    }
}

static void render_row(LineBuf *out, const Suite *row) {
    lb_add(out, "ROW %s kind=%s cases=%" PRId64 " coverage=%" PRId64,
           row->sid, row->kind, row->cases, row->coverage);
}

StatusCode srch_filter(const Registry *reg, const Parsed *parsed, LineBuf *out) {
    StatusCode status = lex_require_subset(parsed, FILTER_KEYS, 5);
    if (status != ST_OK) return status;
    const char *kind = lex_get(parsed, "kind");
    if (kind != NULL && !dom_kind_valid(kind)) return ST_BAD_ARG;
    int64_t min_cov = 0;
    int64_t max_cases = 100000;
    int64_t limit = 20;
    if (lex_get(parsed, "min_cov") != NULL) {
        status = lex_int(lex_get(parsed, "min_cov"), 0, 10000, &min_cov);
        if (status != ST_OK) return status;
    }
    if (lex_get(parsed, "max_cases") != NULL) {
        status = lex_int(lex_get(parsed, "max_cases"), 0, 100000, &max_cases);
        if (status != ST_OK) return status;
    }
    if (lex_get(parsed, "limit") != NULL) {
        status = lex_int(lex_get(parsed, "limit"), 1, 100, &limit);
        if (status != ST_OK) return status;
    }
    const char *order = lex_get(parsed, "order");
    if (order == NULL) order = "id";
    int mode = -1;
    if (strcmp(order, "id") == 0) mode = 0;
    if (strcmp(order, "cases") == 0) mode = 1;
    if (strcmp(order, "coverage") == 0) mode = 2;
    if (strcmp(order, "cases_desc") == 0) mode = 3;
    if (strcmp(order, "coverage_desc") == 0) mode = 4;
    if (mode < 0) return ST_BAD_ARG;
    Suite *rows = NULL;
    size_t count = 0;
    if (reg_count(reg) > 0) {
        rows = (Suite *)malloc(reg_count(reg) * sizeof(Suite));
        if (rows == NULL) return ST_BAD_ARG;
    }
    for (size_t index = 0; index < reg_count(reg); ++index) {
        const Suite *row = &reg->rows[index];
        if (kind != NULL && strcmp(row->kind, kind) != 0) continue;
        if (row->coverage < min_cov || row->cases > max_cases) continue;
        rows[count++] = dom_clone_row(row);
    }
    insertion_sort(rows, count, mode);
    size_t selected = count < (size_t)limit ? count : (size_t)limit;
    lb_add(out, "FILTER %zu", selected);
    for (size_t index = 0; index < selected; ++index) render_row(out, &rows[index]);
    free(rows);
    return ST_OK;
}

typedef struct { int64_t score; char sid[17]; } Score;

StatusCode srch_rank(const Registry *reg, const Parsed *parsed, LineBuf *out) {
    StatusCode status = lex_require_subset(parsed, RANK_KEYS, 2);
    if (status != ST_OK) return status;
    const char *metric = lex_get(parsed, "metric");
    if (metric == NULL) metric = "coverage";
    int64_t limit = 5;
    if (lex_get(parsed, "limit") != NULL) {
        status = lex_int(lex_get(parsed, "limit"), 1, 100, &limit);
        if (status != ST_OK) return status;
    }
    if (strcmp(metric, "coverage") != 0 && strcmp(metric, "cases") != 0
        && strcmp(metric, "deficit") != 0) return ST_BAD_ARG;
    Score *scored = NULL;
    if (reg_count(reg) > 0) {
        scored = (Score *)malloc(reg_count(reg) * sizeof(Score));
        if (scored == NULL) return ST_BAD_ARG;
    }
    for (size_t index = 0; index < reg_count(reg); ++index) {
        scored[index].score = srch_score(&reg->rows[index], metric);
        strcpy(scored[index].sid, reg->rows[index].sid);
    }
    for (size_t index = 1; index < reg_count(reg); ++index) {
        Score key = scored[index];
        size_t position = index;
        while (position > 0 && (scored[position - 1].score < key.score
               || (scored[position - 1].score == key.score
                   && strcmp(scored[position - 1].sid, key.sid) > 0))) {
            scored[position] = scored[position - 1];
            position--;
        }
        scored[position] = key;
    }
    size_t selected = reg_count(reg) < (size_t)limit ? reg_count(reg) : (size_t)limit;
    lb_add(out, "RANK %zu", selected);
    for (size_t index = 0; index < selected; ++index) {
        lb_add(out, "ROW %zu id=%s score=%" PRId64, index + 1, scored[index].sid, scored[index].score);
    }
    free(scored);
    return ST_OK;
}
