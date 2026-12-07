#include "app.hpp"

static Outcome resolve_pair(Store &store, const vector<string> &args,
                            bool need_col, Dataset **a, Dataset **b) {
    size_t want = need_col ? 3 : 2;
    if (args.size() != want) {
        return err_outcome("ARGS");
    }
    if (!get_set(store, args[0], a)) {
        return err_outcome("NOENT");
    }
    if (!get_set(store, args[1], b)) {
        return err_outcome("NOENT");
    }
    if ((*a)->cols != (*b)->cols) {
        return err_outcome("COLS");
    }
    return ok_outcome();
}

Outcome cmd_compare(Store &store, const vector<string> &args) {
    Dataset *a = NULL;
    Dataset *b = NULL;
    Outcome check = resolve_pair(store, args, false, &a, &b);
    if (!check.ok) {
        return check;
    }
    vector<long long> common;
    long long miss_a = 0;
    long long miss_b = 0;
    row_overlap(*a, *b, common, miss_a, miss_b);
    Outcome out = ok_outcome();
    out.common = (long long)common.size();
    out.miss_a = miss_a;
    out.miss_b = miss_b;
    out.cols = a->cols;
    for (int col = 1; col <= a->cols; col += 1) {
        long long diffs = 0;
        long long delta = 0;
        long long peak = 0;
        col_delta(*a, *b, col, common, diffs, delta, peak);
        if (diffs > 0) {
            ColStat stat;
            stat.col = col;
            stat.diffs = diffs;
            stat.delta = delta;
            stat.maxd = peak;
            out.cols_out.push_back(stat);
        }
        out.diffs += diffs;
        out.delta += delta;
    }
    return out;
}

Outcome cmd_diffs(Store &store, const vector<string> &args) {
    Dataset *a = NULL;
    Dataset *b = NULL;
    Outcome check = resolve_pair(store, args, true, &a, &b);
    if (!check.ok) {
        return check;
    }
    long long col = 0;
    if (!parse_int(args[2], col)) {
        return err_outcome("ARGS");
    }
    if (col < 1 || col > a->cols) {
        return err_outcome("RANGE");
    }
    vector<long long> common;
    long long miss_a = 0;
    long long miss_b = 0;
    row_overlap(*a, *b, common, miss_a, miss_b);
    Outcome out = ok_outcome();
    out.col = (int)col;
    out.miss_a = miss_a;
    out.miss_b = miss_b;
    for (size_t i = 0; i < common.size(); i += 1) {
        long long rid = common[i];
        vector<long long> &ra = a->rows[rid];
        vector<long long> &rb = b->rows[rid];
        long long dist = abs_int(ra[col - 1] - rb[col - 1]);
        if (dist == 0) {
            continue;
        }
        DiffRow item;
        item.row = rid;
        item.d = dist;
        item.a = ra[col - 1];
        item.b = rb[col - 1];
        out.rows_out.push_back(item);
        out.delta += dist;
    }
    out.n = (long long)out.rows_out.size();
    return out;
}

Outcome cmd_dump(Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        return err_outcome("ARGS");
    }
    Dataset *ds = NULL;
    if (!get_set(store, args[0], &ds)) {
        return err_outcome("NOENT");
    }
    Outcome out = ok_outcome();
    out.name = ds->name;
    out.cols = ds->cols;
    for (map<long long, vector<long long> >::iterator it = ds->rows.begin();
         it != ds->rows.end(); ++it) {
        DiffRow item;
        item.row = it->first;
        item.d = 0;
        item.a = 0;
        item.b = 0;
        item.v = it->second;
        out.rows_out.push_back(item);
    }
    out.n = (long long)out.rows_out.size();
    return out;
}
