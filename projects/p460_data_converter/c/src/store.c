#include "app.h"

void store_init(Store *st) {
    memset(st, 0, sizeof(Store));
}

Dataset *find_ds(Store *st, const char *name) {
    for (int idx = 0; idx < st->nds; idx += 1) {
        if (strcmp(st->datasets[idx].name, name) == 0) {
            return &st->datasets[idx];
        }
    }
    return NULL;
}

Dataset *create_ds(Store *st, const char *name, const char *fmt) {
    Dataset *ds = &st->datasets[st->nds];
    memset(ds, 0, sizeof(Dataset));
    strcpy(ds->name, name);
    strcpy(ds->fmt, fmt);
    ds->ncols = 0;
    ds->nrows = 0;
    st->nds += 1;
    return ds;
}

int find_col(const Dataset *ds, const char *name) {
    for (int idx = 0; idx < ds->ncols; idx += 1) {
        if (strcmp(ds->cols[idx].name, name) == 0) {
            return idx;
        }
    }
    return -1;
}

void add_col(Dataset *ds, const char *name, const char *type) {
    Column *col = &ds->cols[ds->ncols];
    strcpy(col->name, name);
    strcpy(col->type, type);
    ds->ncols += 1;
}

int add_row(Dataset *ds, char cells[MAX_COLS][MAX_CELL]) {
    int idx = ds->nrows;
    for (int c = 0; c < ds->ncols; c += 1) {
        strcpy(ds->rows[idx].cells[c], cells[c]);
    }
    ds->nrows += 1;
    return idx;
}

const char *get_cell(const Dataset *ds, int ridx, int cidx) {
    return ds->rows[ridx].cells[cidx];
}

void set_cell(Dataset *ds, int ridx, int cidx, const char *value) {
    strcpy(ds->rows[ridx].cells[cidx], value);
}

int delete_row(Dataset *ds, int ridx) {
    for (int pos = ridx; pos + 1 < ds->nrows; pos += 1) {
        ds->rows[pos] = ds->rows[pos + 1];
    }
    ds->nrows -= 1;
    return ds->nrows;
}

void copy_dataset(Dataset *dst, const Dataset *src) {
    memcpy(dst, src, sizeof(Dataset));
}
