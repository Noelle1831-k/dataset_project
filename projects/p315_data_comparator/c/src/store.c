#include "app.h"

void store_init(Store *store) {
    store->nsets = 0;
    store->seq = 0;
}

Dataset *get_set(Store *store, const char *name) {
    for (int i = 0; i < store->nsets; i += 1) {
        if (strcmp(store->sets[i].name, name) == 0) {
            return &store->sets[i];
        }
    }
    return NULL;
}

Dataset *create_set(Store *store, const char *name, int cols) {
    Dataset *ds = &store->sets[store->nsets];
    memset(ds, 0, sizeof(*ds));
    snprintf(ds->name, sizeof(ds->name), "%s", name);
    ds->cols = cols;
    store->nsets += 1;
    store->seq += 1;
    return ds;
}

Row *get_row(Dataset *ds, ll row_id) {
    int lo = 0;
    int hi = ds->nrows - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (ds->rows[mid].id == row_id) {
            return &ds->rows[mid];
        }
        if (ds->rows[mid].id < row_id) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return NULL;
}

bool add_row(Dataset *ds, ll row_id, ll *vals, int nvals) {
    if (ds->nrows >= MAX_ROWS) {
        return false;
    }
    int pos = ds->nrows;
    for (int i = 0; i < ds->nrows; i += 1) {
        if (ds->rows[i].id > row_id) {
            pos = i;
            break;
        }
    }
    for (int i = ds->nrows; i > pos; i -= 1) {
        ds->rows[i] = ds->rows[i - 1];
    }
    Row *row = &ds->rows[pos];
    row->id = row_id;
    for (int j = 0; j < ds->cols; j += 1) {
        row->v[j] = j < nvals ? vals[j] : 0;
    }
    ds->nrows += 1;
    return true;
}

bool del_row(Dataset *ds, ll row_id) {
    Row *row = get_row(ds, row_id);
    if (row == NULL) {
        return false;
    }
    int pos = (int)(row - ds->rows);
    for (int i = pos; i + 1 < ds->nrows; i += 1) {
        ds->rows[i] = ds->rows[i + 1];
    }
    ds->nrows -= 1;
    return true;
}

void set_cell(Dataset *ds, ll row_id, int col, ll val) {
    Row *row = get_row(ds, row_id);
    if (row != NULL && col >= 1 && col <= ds->cols) {
        row->v[col - 1] = val;
    }
}

void clone_store(const Store *src, Store *dst) {
    *dst = *src;
}
