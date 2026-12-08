#include "common.h"

static size_t search_column;
static size_t search_width;

static int search_compare_rows(const void *left, const void *right) {
    const int64_t *a = *(const int64_t *const *)left;
    const int64_t *b = *(const int64_t *const *)right;
    size_t i;
    if (a[search_column] != b[search_column]) {
        return a[search_column] < b[search_column] ? -1 : 1;
    }
    for (i = 0; i < search_width; i++) {
        if (a[i] != b[i]) {
            return a[i] < b[i] ? -1 : 1;
        }
    }
    return 0;
}

StatusCode srch_filter(const Dataset *dataset, size_t column, int64_t low, int64_t high,
                       int64_t **out, size_t *nrows) {
    size_t i;
    size_t kept = 0;
    int64_t *cells = NULL;
    *out = NULL;
    *nrows = 0;
    for (i = 0; i < dataset->nrows; i++) {
        int64_t value = dataset->cells[i * dataset->ncols + column];
        if (value >= low && value <= high) {
            kept++;
        }
    }
    if (kept == 0) {
        return ST_OK;
    }
    cells = (int64_t *)malloc(kept * dataset->ncols * sizeof(int64_t));
    if (cells == NULL) {
        return ST_MEMORY;
    }
    kept = 0;
    for (i = 0; i < dataset->nrows; i++) {
        int64_t value = dataset->cells[i * dataset->ncols + column];
        if (value >= low && value <= high) {
            memcpy(cells + kept * dataset->ncols, dataset->cells + i * dataset->ncols,
                   dataset->ncols * sizeof(int64_t));
            kept++;
        }
    }
    *out = cells;
    *nrows = kept;
    return ST_OK;
}

StatusCode srch_dedupe(const Dataset *dataset, int64_t **out, size_t *nrows) {
    size_t i;
    size_t j;
    size_t kept = 0;
    int64_t *cells;
    *out = NULL;
    *nrows = 0;
    if (dataset->nrows == 0) {
        return ST_OK;
    }
    cells = (int64_t *)malloc(dataset->nrows * dataset->ncols * sizeof(int64_t));
    if (cells == NULL) {
        return ST_MEMORY;
    }
    for (i = 0; i < dataset->nrows; i++) {
        bool duplicate = false;
        for (j = 0; j < kept; j++) {
            if (memcmp(cells + j * dataset->ncols, dataset->cells + i * dataset->ncols,
                       dataset->ncols * sizeof(int64_t)) == 0) {
                duplicate = true;
                break;
            }
        }
        if (!duplicate) {
            memcpy(cells + kept * dataset->ncols, dataset->cells + i * dataset->ncols,
                   dataset->ncols * sizeof(int64_t));
            kept++;
        }
    }
    *out = cells;
    *nrows = kept;
    return ST_OK;
}

StatusCode srch_sort(const Dataset *dataset, size_t column, int64_t **out, size_t *nrows) {
    const int64_t **pointers;
    int64_t *cells;
    size_t i;
    *out = NULL;
    *nrows = 0;
    if (dataset->nrows == 0) {
        return ST_OK;
    }
    pointers = (const int64_t **)malloc(dataset->nrows * sizeof(int64_t *));
    cells = (int64_t *)malloc(dataset->nrows * dataset->ncols * sizeof(int64_t));
    if (pointers == NULL || cells == NULL) {
        free(pointers);
        free(cells);
        return ST_MEMORY;
    }
    for (i = 0; i < dataset->nrows; i++) {
        pointers[i] = dataset->cells + i * dataset->ncols;
    }
    search_column = column;
    search_width = dataset->ncols;
    qsort(pointers, dataset->nrows, sizeof(int64_t *), search_compare_rows);
    for (i = 0; i < dataset->nrows; i++) {
        memcpy(cells + i * dataset->ncols, pointers[i], dataset->ncols * sizeof(int64_t));
    }
    free(pointers);
    *out = cells;
    *nrows = dataset->nrows;
    return ST_OK;
}

StatusCode srch_reverse(const Dataset *dataset, int64_t **out, size_t *nrows) {
    int64_t *cells;
    size_t i;
    *out = NULL;
    *nrows = 0;
    if (dataset->nrows == 0) {
        return ST_OK;
    }
    cells = (int64_t *)malloc(dataset->nrows * dataset->ncols * sizeof(int64_t));
    if (cells == NULL) {
        return ST_MEMORY;
    }
    for (i = 0; i < dataset->nrows; i++) {
        memcpy(cells + i * dataset->ncols,
               dataset->cells + (dataset->nrows - 1 - i) * dataset->ncols,
               dataset->ncols * sizeof(int64_t));
    }
    *out = cells;
    *nrows = dataset->nrows;
    return ST_OK;
}

size_t srch_unique(const Dataset *dataset) {
    size_t i;
    size_t j;
    size_t unique = 0;
    for (i = 0; i < dataset->nrows; i++) {
        bool seen = false;
        for (j = 0; j < i; j++) {
            if (memcmp(dataset->cells + j * dataset->ncols, dataset->cells + i * dataset->ncols,
                       dataset->ncols * sizeof(int64_t)) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            unique++;
        }
    }
    return unique;
}

int64_t srch_value(const Dataset *dataset, const char *metric) {
    size_t i;
    size_t j;
    int64_t total = 0;
    if (strcmp(metric, "rows") == 0) {
        return (int64_t)dataset->nrows;
    }
    if (strcmp(metric, "unique") == 0) {
        return (int64_t)srch_unique(dataset);
    }
    for (i = 0; i < dataset->nrows; i++) {
        for (j = 0; j < dataset->ncols; j++) {
            total += dataset->cells[i * dataset->ncols + j];
        }
    }
    return total;
}

static int search_compare_ranked(const void *left, const void *right) {
    const RankedRow *a = (const RankedRow *)left;
    const RankedRow *b = (const RankedRow *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

StatusCode srch_rank(const Registry *registry, const char *metric, int64_t top,
                     RankedRow **out, size_t *count) {
    size_t i;
    size_t total = reg_count(registry);
    RankedRow *rows;
    *out = NULL;
    *count = 0;
    if (total == 0) {
        return ST_OK;
    }
    rows = (RankedRow *)malloc(total * sizeof(RankedRow));
    if (rows == NULL) {
        return ST_MEMORY;
    }
    for (i = 0; i < total; i++) {
        const Dataset *dataset = reg_at((Registry *)registry, i);
        strcpy(rows[i].id, dataset->id);
        rows[i].value = srch_value(dataset, metric);
    }
    qsort(rows, total, sizeof(RankedRow), search_compare_ranked);
    *count = (size_t)top < total ? (size_t)top : total;
    *out = rows;
    return ST_OK;
}
