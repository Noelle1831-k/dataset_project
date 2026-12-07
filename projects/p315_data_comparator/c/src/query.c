#include "app.h"

static Outcome resolve_pair(Store *store, char *args[], int nargs,
                            bool need_col, Dataset **a, Dataset **b) {
    int want = need_col ? 3 : 2;
    if (nargs != want) {
        return err_outcome("ARGS");
    }
    *a = get_set(store, args[0]);
    if (*a == NULL) {
        return err_outcome("NOENT");
    }
    *b = get_set(store, args[1]);
    if (*b == NULL) {
        return err_outcome("NOENT");
    }
    if ((*a)->cols != (*b)->cols) {
        return err_outcome("COLS");
    }
    return ok_outcome();
}

Outcome cmd_compare(Store *store, char *args[], int nargs) {
    Dataset *a = NULL;
    Dataset *b = NULL;
    Outcome check = resolve_pair(store, args, nargs, false, &a, &b);
    if (!check.ok) {
        return check;
    }
    ll common[MAX_ROWS];
    int ncommon = 0;
    ll miss_a = 0;
    ll miss_b = 0;
    row_overlap(a, b, common, &ncommon, &miss_a, &miss_b);
    Outcome out = ok_outcome();
    out.common = (ll)ncommon;
    out.miss_a = miss_a;
    out.miss_b = miss_b;
    out.cols = a->cols;
    for (int col = 1; col <= a->cols; col += 1) {
        ll diffs = 0;
        ll delta = 0;
        ll peak = 0;
        col_delta(a, b, col, common, ncommon, &diffs, &delta, &peak);
        if (diffs > 0) {
            ColStat stat;
            stat.col = col;
            stat.diffs = diffs;
            stat.delta = delta;
            stat.maxd = peak;
            out.cols_out[out.ncols] = stat;
            out.ncols += 1;
        }
        out.diffs += diffs;
        out.delta += delta;
    }
    return out;
}

Outcome cmd_diffs(Store *store, char *args[], int nargs) {
    Dataset *a = NULL;
    Dataset *b = NULL;
    Outcome check = resolve_pair(store, args, nargs, true, &a, &b);
    if (!check.ok) {
        return check;
    }
    ll col = 0;
    if (!parse_int(args[2], &col)) {
        return err_outcome("ARGS");
    }
    if (col < 1 || col > a->cols) {
        return err_outcome("RANGE");
    }
    ll common[MAX_ROWS];
    int ncommon = 0;
    ll miss_a = 0;
    ll miss_b = 0;
    row_overlap(a, b, common, &ncommon, &miss_a, &miss_b);
    Outcome out = ok_outcome();
    out.col = (int)col;
    out.miss_a = miss_a;
    out.miss_b = miss_b;
    for (int i = 0; i < ncommon; i += 1) {
        Row *ra = get_row(a, common[i]);
        Row *rb = get_row(b, common[i]);
        ll dist = abs_int(ra->v[col - 1] - rb->v[col - 1]);
        if (dist == 0) {
            continue;
        }
        DiffRow item;
        memset(&item, 0, sizeof(item));
        item.row = common[i];
        item.d = dist;
        item.a = ra->v[col - 1];
        item.b = rb->v[col - 1];
        out.rows_out[out.nrows] = item;
        out.nrows += 1;
        out.delta += dist;
    }
    out.n = (ll)out.nrows;
    return out;
}

Outcome cmd_dump(Store *store, char *args[], int nargs) {
    if (nargs != 1) {
        return err_outcome("ARGS");
    }
    Dataset *ds = get_set(store, args[0]);
    if (ds == NULL) {
        return err_outcome("NOENT");
    }
    Outcome out = ok_outcome();
    snprintf(out.name, sizeof(out.name), "%s", ds->name);
    out.cols = ds->cols;
    for (int i = 0; i < ds->nrows; i += 1) {
        DiffRow item;
        memset(&item, 0, sizeof(item));
        item.row = ds->rows[i].id;
        for (int j = 0; j < ds->cols; j += 1) {
            item.v[j] = ds->rows[i].v[j];
        }
        out.rows_out[out.nrows] = item;
        out.nrows += 1;
    }
    out.n = (ll)out.nrows;
    return out;
}
