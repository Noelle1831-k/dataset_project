#include "common.h"

static int domain_row_compare(const void *left, const void *right) {
    const DomRow *a = (const DomRow *)left;
    const DomRow *b = (const DomRow *)right;
    return strcmp(a->id, b->id);
}

void dom_init(DomDataset *dataset, const char *ident, int ncols) {
    memset(dataset, 0, sizeof(*dataset));
    strncpy(dataset->id, ident, DOM_MAX_ID);
    dataset->id[DOM_MAX_ID] = '\0';
    dataset->ncols = ncols;
    dataset->rows = NULL;
    dataset->nrows = 0;
    dataset->capacity = 0;
}

void dom_sort(DomDataset *dataset) {
    if (dataset->nrows > 1) {
        qsort(dataset->rows, (size_t)dataset->nrows, sizeof(DomRow), domain_row_compare);
    }
}

DomRow *dom_find(DomDataset *dataset, const char *row_id) {
    for (int index = 0; index < dataset->nrows; index += 1) {
        if (strcmp(dataset->rows[index].id, row_id) == 0) {
            return &dataset->rows[index];
        }
    }
    return NULL;
}

StatusCode dom_put(DomDataset *dataset, const char *row_id, const int64_t *vals) {
    DomRow *existing = dom_find(dataset, row_id);
    if (existing != NULL) {
        for (int col = 0; col < dataset->ncols; col += 1) {
            existing->vals[col] = vals[col];
        }
        return ST_OK;
    }
    if (dataset->nrows >= dataset->capacity) {
        const int next_capacity = dataset->capacity == 0 ? 8 : dataset->capacity * 2;
        DomRow *grown = (DomRow *)realloc(dataset->rows, (size_t)next_capacity * sizeof(DomRow));
        if (grown == NULL) {
            return ST_BAD_ARG;
        }
        dataset->rows = grown;
        dataset->capacity = next_capacity;
    }
    DomRow *row = &dataset->rows[dataset->nrows];
    const size_t length = strlen(row_id);
    if (length > DOM_MAX_ID) {
        return ST_BAD_ARG;
    }
    memcpy(row->id, row_id, length + 1);
    for (int col = 0; col < dataset->ncols; col += 1) {
        row->vals[col] = vals[col];
    }
    dataset->nrows += 1;
    dom_sort(dataset);
    return ST_OK;
}

bool dom_erase(DomDataset *dataset, const char *row_id) {
    DomRow *row = dom_find(dataset, row_id);
    if (row == NULL) {
        return false;
    }
    const int index = (int)(row - dataset->rows);
    if (index + 1 < dataset->nrows) {
        memmove(&dataset->rows[index], &dataset->rows[index + 1],
                (size_t)(dataset->nrows - index - 1) * sizeof(DomRow));
    }
    dataset->nrows -= 1;
    return true;
}

bool dom_same(const int64_t *left, const int64_t *right, int ncols) {
    for (int col = 0; col < ncols; col += 1) {
        if (left[col] != right[col]) {
            return false;
        }
    }
    return true;
}

void dom_encode(const int64_t *vals, int ncols, char *buffer, size_t capacity) {
    size_t used = 0;
    buffer[0] = '\0';
    for (int col = 0; col < ncols; col += 1) {
        const char *separator = col == 0 ? "" : ",";
        const int written = snprintf(buffer + used, capacity - used,
                                      "%s%" PRId64, separator, vals[col]);
        if (written < 0 || (size_t)written >= capacity - used) {
            buffer[capacity - 1] = '\0';
            return;
        }
        used += (size_t)written;
    }
}
