#include "app.h"

static int rank_cmp(const void *lhs, const void *rhs) {
    const DiffRow *x = (const DiffRow *)lhs;
    const DiffRow *y = (const DiffRow *)rhs;
    if (x->d != y->d) {
        return x->d > y->d ? -1 : 1;
    }
    if (x->row < y->row) {
        return -1;
    }
    return x->row > y->row ? 1 : 0;
}

static Outcome rank_by_delta(Dataset *a, Dataset *b, int col, ll limit) {
    ll common[MAX_ROWS];
    int ncommon = 0;
    ll miss_a = 0;
    ll miss_b = 0;
    row_overlap(a, b, common, &ncommon, &miss_a, &miss_b);
    Outcome out = ok_outcome();
    out.col = col;
    out.miss_a = miss_a;
    out.miss_b = miss_b;
    for (int i = 0; i < ncommon; i += 1) {
        Row *ra = get_row(a, common[i]);
        Row *rb = get_row(b, common[i]);
        DiffRow item;
        memset(&item, 0, sizeof(item));
        item.row = common[i];
        item.a = ra->v[col - 1];
        item.b = rb->v[col - 1];
        item.d = abs_int(item.a - item.b);
        out.rows_out[out.nrows] = item;
        out.nrows += 1;
    }
    qsort(out.rows_out, (size_t)out.nrows, sizeof(DiffRow), rank_cmp);
    if ((ll)out.nrows > limit) {
        out.nrows = (int)limit;
    }
    out.n = (ll)out.nrows;
    return out;
}

Outcome cmd_rank(Store *store, char *args[], int nargs) {
    if (nargs != 4) {
        return err_outcome("ARGS");
    }
    Dataset *a = get_set(store, args[0]);
    if (a == NULL) {
        return err_outcome("NOENT");
    }
    Dataset *b = get_set(store, args[1]);
    if (b == NULL) {
        return err_outcome("NOENT");
    }
    if (a->cols != b->cols) {
        return err_outcome("COLS");
    }
    ll col = 0;
    if (!parse_int(args[2], &col)) {
        return err_outcome("ARGS");
    }
    if (col < 1 || col > a->cols) {
        return err_outcome("RANGE");
    }
    ll k = 0;
    if (!parse_int(args[3], &k)) {
        return err_outcome("ARGS");
    }
    if (k < 1 || k > 50) {
        return err_outcome("RANGE");
    }
    Outcome out = rank_by_delta(a, b, (int)col, k);
    out.k = k;
    return out;
}

Outcome cmd_stats(Store *store, char *args[], int nargs) {
    if (nargs != 1) {
        return err_outcome("ARGS");
    }
    Dataset *ds = get_set(store, args[0]);
    if (ds == NULL) {
        return err_outcome("NOENT");
    }
    Outcome out = ok_outcome();
    out.stats = stats_of(ds);
    return out;
}
