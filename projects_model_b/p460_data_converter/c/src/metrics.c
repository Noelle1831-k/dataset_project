#include "common.h"

static int int_compare(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

static StatusCode resolve_int_column(Registry *reg, const char *id, const char *col,
                                     Dataset **dataset, int *index) {
    *dataset = reg_find(reg, id);
    if (*dataset == NULL) return ST_NOT_FOUND;
    *index = reg_column_index(*dataset, col);
    if (*index < 0) return ST_NOT_FOUND;
    if ((*dataset)->cols[*index].kind != KIND_INT) return ST_TYPE;
    if ((*dataset)->nrows == 0) return ST_EMPTY;
    return ST_OK;
}

StatusCode met_report(Registry *reg, const char *id, const char *col,
                      char *out, size_t cap) {
    Dataset *dataset = NULL;
    int index = 0;
    const StatusCode status = resolve_int_column(reg, id, col, &dataset, &index);
    if (status == ST_NOT_FOUND) return ST_NOT_FOUND;
    if (status == ST_TYPE) return ST_TYPE;
    if (status == ST_EMPTY) return ST_EMPTY;
    int64_t values[MAX_ROWS];
    int64_t total = 0;
    for (int r = 0; r < dataset->nrows; ++r) {
        lex_int(dataset->cells[r][index], &values[r],
                INT64_C(-1000000000), INT64_C(1000000000));
        total += values[r];
    }
    qsort(values, (size_t)dataset->nrows, sizeof(int64_t), int_compare);
    const int n = dataset->nrows;
    const int64_t mean = lex_trunc_div(total, n);
    const int64_t median = values[(n - 1) / 2];
    const int p90_index = (90 * n + 99) / 100 - 1;
    const int64_t p90 = values[p90_index];
    snprintf(out, cap,
             "STAT id=%s col=%s count=%d sum=%" PRId64 " min=%" PRId64
             " max=%" PRId64 " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64,
             id, col, n, total, values[0], values[n - 1], mean, median, p90);
    return ST_OK;
}
