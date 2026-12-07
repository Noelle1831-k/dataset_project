#include "app.h"

Outcome cmd_create(Store *store, History *hist, char *args[], int nargs) {
    if (nargs != 2) {
        return err_outcome("ARGS");
    }
    if (!is_name(args[0])) {
        return err_outcome("ARGS");
    }
    ll cols = 0;
    if (!parse_int(args[1], &cols)) {
        return err_outcome("ARGS");
    }
    if (cols < 1 || cols > MAX_COLS) {
        return err_outcome("RANGE");
    }
    if (get_set(store, args[0]) != NULL) {
        return err_outcome("DUP");
    }
    if (store->nsets >= MAX_SETS) {
        return err_outcome("LIMIT");
    }
    hist_push(hist, store);
    create_set(store, args[0], (int)cols);
    Outcome out = ok_outcome();
    snprintf(out.name, sizeof(out.name), "%s", args[0]);
    out.cols = (int)cols;
    return out;
}

Outcome cmd_add(Store *store, History *hist, char *args[], int nargs) {
    if (nargs < 3) {
        return err_outcome("ARGS");
    }
    Dataset *ds = get_set(store, args[0]);
    if (ds == NULL) {
        return err_outcome("NOENT");
    }
    ll row_id = 0;
    if (!parse_int(args[1], &row_id)) {
        return err_outcome("ARGS");
    }
    if (row_id < 1 || row_id > MAX_ROW_ID) {
        return err_outcome("RANGE");
    }
    if (nargs != 2 + ds->cols) {
        return err_outcome("ARITY");
    }
    ll values[MAX_COLS];
    for (int i = 2; i < nargs; i += 1) {
        ll val = 0;
        if (!parse_int(args[i], &val)) {
            return err_outcome("ARGS");
        }
        if (val < VALUE_MIN || val > VALUE_MAX) {
            return err_outcome("RANGE");
        }
        values[i - 2] = val;
    }
    if (get_row(ds, row_id) != NULL) {
        return err_outcome("DUPROW");
    }
    if (ds->nrows >= MAX_ROWS) {
        return err_outcome("LIMIT");
    }
    hist_push(hist, store);
    add_row(ds, row_id, values, ds->cols);
    Outcome out = ok_outcome();
    snprintf(out.name, sizeof(out.name), "%s", ds->name);
    out.row = row_id;
    return out;
}

Outcome cmd_set(Store *store, History *hist, char *args[], int nargs) {
    if (nargs != 4) {
        return err_outcome("ARGS");
    }
    Dataset *ds = get_set(store, args[0]);
    if (ds == NULL) {
        return err_outcome("NOENT");
    }
    ll row_id = 0;
    if (!parse_int(args[1], &row_id)) {
        return err_outcome("ARGS");
    }
    if (get_row(ds, row_id) == NULL) {
        return err_outcome("NOROW");
    }
    ll raw_col = 0;
    if (!parse_int(args[2], &raw_col)) {
        return err_outcome("ARGS");
    }
    if (raw_col < 1 || raw_col > ds->cols) {
        return err_outcome("RANGE");
    }
    ll val = 0;
    if (!parse_int(args[3], &val)) {
        return err_outcome("ARGS");
    }
    if (val < VALUE_MIN || val > VALUE_MAX) {
        return err_outcome("RANGE");
    }
    hist_push(hist, store);
    set_cell(ds, row_id, (int)raw_col, val);
    Outcome out = ok_outcome();
    snprintf(out.name, sizeof(out.name), "%s", ds->name);
    out.row = row_id;
    out.col = (int)raw_col;
    out.val = val;
    return out;
}

Outcome cmd_del(Store *store, History *hist, char *args[], int nargs) {
    if (nargs != 2) {
        return err_outcome("ARGS");
    }
    Dataset *ds = get_set(store, args[0]);
    if (ds == NULL) {
        return err_outcome("NOENT");
    }
    ll row_id = 0;
    if (!parse_row_id(args[1], &row_id)) {
        return err_outcome("ARGS");
    }
    if (get_row(ds, row_id) == NULL) {
        return err_outcome("NOROW");
    }
    hist_push(hist, store);
    del_row(ds, row_id);
    Outcome out = ok_outcome();
    snprintf(out.name, sizeof(out.name), "%s", ds->name);
    out.row = row_id;
    return out;
}

Outcome cmd_undo(Store *store, History *hist, char *args[], int nargs) {
    if (nargs > 1) {
        return err_outcome("ARGS");
    }
    ll count = 1;
    if (nargs == 1 && !parse_count(args[0], &count)) {
        return err_outcome("RANGE");
    }
    if (count > hist_depth(hist)) {
        return err_outcome("EMPTY");
    }
    ll before = hist_depth(hist);
    int applied = hist_undo(hist, store, (int)count);
    Outcome out = ok_outcome();
    out.n = before - hist_depth(hist);
    out.depth = hist_depth(hist);
    (void)applied;
    return out;
}
