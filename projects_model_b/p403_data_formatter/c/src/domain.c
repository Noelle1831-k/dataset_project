#include "common.h"

static bool dom_valid_identity(const char *text) {
    size_t i;
    size_t length;
    if (text == NULL) {
        return false;
    }
    length = strlen(text);
    if (length < 1 || length > FMT_MAX_ID) {
        return false;
    }
    for (i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

static bool dom_valid_column(const char *text) {
    size_t i;
    size_t length = strlen(text);
    if (length < 1 || length > FMT_MAX_COL_NAME) {
        return false;
    }
    if (!isalpha((unsigned char)text[0])) {
        return false;
    }
    for (i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (!isalnum(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

void dom_init(Dataset *dataset) {
    memset(dataset, 0, sizeof(*dataset));
    dataset->version = 1;
}

void dom_free(Dataset *dataset) {
    size_t i;
    free(dataset->cells);
    for (i = 0; i < dataset->nsnapshots; i++) {
        free(dataset->snapshots[i].cells);
    }
    free(dataset->snapshots);
    memset(dataset, 0, sizeof(*dataset));
}

StatusCode dom_build(Dataset *dataset, const char *id, const char *name,
                     const TokenList *columns) {
    size_t i;
    size_t j;
    dom_init(dataset);
    if (!dom_valid_identity(id) || !dom_valid_identity(name)) {
        return ST_BAD_ARG;
    }
    if (columns->count < 1 || columns->count > FMT_MAX_COLS) {
        return ST_BAD_ARG;
    }
    strcpy(dataset->id, id);
    strcpy(dataset->name, name);
    for (i = 0; i < columns->count; i++) {
        if (!dom_valid_column(columns->items[i])) {
            return ST_BAD_ARG;
        }
        for (j = 0; j < i; j++) {
            if (strcmp(dataset->columns[j], columns->items[i]) == 0) {
                return ST_BAD_ARG;
            }
        }
        strcpy(dataset->columns[i], columns->items[i]);
    }
    dataset->ncols = columns->count;
    return ST_OK;
}

StatusCode dom_append(Dataset *dataset, const int64_t *values, size_t width) {
    size_t needed;
    size_t capacity;
    int64_t *grown;
    if (width != dataset->ncols) {
        return ST_BAD_ARG;
    }
    needed = dataset->nrows + 1;
    if (needed > dataset->rowcap) {
        capacity = dataset->rowcap == 0 ? 4 : dataset->rowcap * 2;
        while (capacity < needed) {
            capacity *= 2;
        }
        grown = (int64_t *)realloc(dataset->cells, capacity * dataset->ncols * sizeof(int64_t));
        if (grown == NULL) {
            return ST_MEMORY;
        }
        dataset->cells = grown;
        dataset->rowcap = capacity;
    }
    memcpy(dataset->cells + dataset->nrows * dataset->ncols, values,
           dataset->ncols * sizeof(int64_t));
    dataset->nrows++;
    dataset->version++;
    return ST_OK;
}

void dom_replace(Dataset *dataset, int64_t *cells, size_t nrows) {
    free(dataset->cells);
    dataset->cells = cells;
    dataset->nrows = nrows;
    dataset->rowcap = nrows;
    dataset->version++;
}

StatusCode dom_copy_cells(const Dataset *dataset, int64_t **out, size_t *nrows) {
    size_t count = dataset->nrows * dataset->ncols;
    int64_t *copy = NULL;
    if (count > 0) {
        copy = (int64_t *)malloc(count * sizeof(int64_t));
        if (copy == NULL) {
            return ST_MEMORY;
        }
        memcpy(copy, dataset->cells, count * sizeof(int64_t));
    }
    *out = copy;
    *nrows = dataset->nrows;
    return ST_OK;
}
