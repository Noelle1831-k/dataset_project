#include "app.h"

static void *checked_alloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        fail(ERR_MEMORY);
        exit(1);
    }
    return ptr;
}

static void table_free(Table *table) {
    for (int i = 0; i < table->nrows; i += 1) {
        free(table->rows[i].vals);
        table->rows[i].vals = NULL;
    }
    free(table->rows);
    table->rows = NULL;
    table->nrows = 0;
    table->cap = 0;
}

static void table_copy(Table *dst, const Table *src) {
    memcpy(dst->name, src->name, sizeof(dst->name));
    dst->ncols = src->ncols;
    memcpy(dst->cols, src->cols, sizeof(dst->cols));
    dst->nrows = src->nrows;
    dst->cap = src->nrows;
    dst->rows = NULL;
    if (src->nrows > 0) {
        dst->rows = (Row *)checked_alloc(sizeof(Row) * (size_t)src->nrows);
        for (int i = 0; i < src->nrows; i += 1) {
            dst->rows[i].id = src->rows[i].id;
            dst->rows[i].vals = NULL;
            if (src->ncols > 0) {
                dst->rows[i].vals = (long long *)checked_alloc(sizeof(long long) * (size_t)src->ncols);
                memcpy(dst->rows[i].vals, src->rows[i].vals, sizeof(long long) * (size_t)src->ncols);
            }
        }
    }
}

void store_init(Store *store) {
    store->ntables = 0;
    store->cap = 0;
    store->tables = NULL;
}

void store_clear(Store *store) {
    for (int i = 0; i < store->ntables; i += 1) {
        table_free(&store->tables[i]);
    }
    free(store->tables);
    store->tables = NULL;
    store->ntables = 0;
    store->cap = 0;
}

int store_count(const Store *store) {
    return store->ntables;
}

Table *store_find(Store *store, const char *name) {
    for (int i = 0; i < store->ntables; i += 1) {
        if (strcmp(store->tables[i].name, name) == 0) {
            return &store->tables[i];
        }
    }
    return NULL;
}

Table *store_add(Store *store, const char *name, char cols[][MAX_NAME], int ncols) {
    if (store->ntables >= store->cap) {
        int next = store->cap == 0 ? 4 : store->cap * 2;
        Table *grown = (Table *)realloc(store->tables, sizeof(Table) * (size_t)next);
        if (grown == NULL) {
            fail(ERR_MEMORY);
            exit(1);
        }
        store->tables = grown;
        store->cap = next;
    }
    Table *table = &store->tables[store->ntables];
    memset(table, 0, sizeof(Table));
    strcpy(table->name, name);
    table->ncols = ncols;
    for (int i = 0; i < ncols; i += 1) {
        strcpy(table->cols[i], cols[i]);
    }
    store->ntables += 1;
    return table;
}

Store *store_clone(const Store *src) {
    Store *copy = (Store *)checked_alloc(sizeof(Store));
    store_init(copy);
    copy->ntables = src->ntables;
    copy->cap = src->ntables;
    if (src->ntables > 0) {
        copy->tables = (Table *)checked_alloc(sizeof(Table) * (size_t)src->ntables);
        for (int i = 0; i < src->ntables; i += 1) {
            table_copy(&copy->tables[i], &src->tables[i]);
        }
    }
    return copy;
}

void store_restore(Store *dst, const Store *src) {
    store_clear(dst);
    dst->ntables = src->ntables;
    dst->cap = src->ntables;
    if (src->ntables > 0) {
        dst->tables = (Table *)checked_alloc(sizeof(Table) * (size_t)src->ntables);
        for (int i = 0; i < src->ntables; i += 1) {
            table_copy(&dst->tables[i], &src->tables[i]);
        }
    }
}

void store_free(Store *store) {
    store_clear(store);
    free(store);
}

int table_col_index(const Table *table, const char *col) {
    for (int i = 0; i < table->ncols; i += 1) {
        if (strcmp(table->cols[i], col) == 0) {
            return i;
        }
    }
    return -1;
}

Row *table_find_row_const(const Table *table, long long id) {
    int low = 0;
    int high = table->nrows - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (table->rows[mid].id == id) {
            return (Row *)&table->rows[mid];
        }
        if (table->rows[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return NULL;
}

Row *table_find_row(Table *table, long long id) {
    return table_find_row_const(table, id);
}

int table_insert_row(Table *table, long long id, const long long *vals) {
    Row *row = NULL;
    if (table->nrows >= table->cap) {
        int next = table->cap == 0 ? 4 : table->cap * 2;
        Row *grown = (Row *)realloc(table->rows, sizeof(Row) * (size_t)next);
        if (grown == NULL) {
            fail(ERR_MEMORY);
            exit(1);
        }
        table->rows = grown;
        table->cap = next;
    }
    int pos = table->nrows;
    while (pos > 0 && table->rows[pos - 1].id > id) {
        table->rows[pos] = table->rows[pos - 1];
        pos -= 1;
    }
    row = &table->rows[pos];
    row->id = id;
    row->vals = NULL;
    if (table->ncols > 0) {
        row->vals = (long long *)checked_alloc(sizeof(long long) * (size_t)table->ncols);
        memcpy(row->vals, vals, sizeof(long long) * (size_t)table->ncols);
    }
    table->nrows += 1;
    return 0;
}

int table_remove_row(Table *table, long long id) {
    for (int i = 0; i < table->nrows; i += 1) {
        if (table->rows[i].id == id) {
            free(table->rows[i].vals);
            for (int j = i; j + 1 < table->nrows; j += 1) {
                table->rows[j] = table->rows[j + 1];
            }
            table->nrows -= 1;
            return 1;
        }
    }
    return 0;
}

long long table_row_count(const Table *table) {
    return (long long)table->nrows;
}
