#include "app.hpp"

static bool rank_less(const DiffRow &x, const DiffRow &y) {
    if (x.d != y.d) {
        return x.d > y.d;
    }
    return x.row < y.row;
}

static Outcome rank_by_delta(Dataset &a, Dataset &b, int col, long long limit) {
    vector<long long> common;
    long long miss_a = 0;
    long long miss_b = 0;
    row_overlap(a, b, common, miss_a, miss_b);
    Outcome out = ok_outcome();
    out.col = col;
    out.n = 0;
    out.miss_a = miss_a;
    out.miss_b = miss_b;
    for (size_t i = 0; i < common.size(); i += 1) {
        long long rid = common[i];
        DiffRow item;
        item.row = rid;
        item.a = a.rows[rid][col - 1];
        item.b = b.rows[rid][col - 1];
        item.d = abs_int(item.a - item.b);
        out.rows_out.push_back(item);
    }
    sort(out.rows_out.begin(), out.rows_out.end(), rank_less);
    if ((long long)out.rows_out.size() > limit) {
        out.rows_out.resize((size_t)limit);
    }
    out.n = (long long)out.rows_out.size();
    return out;
}

Outcome cmd_rank(Store &store, const vector<string> &args) {
    if (args.size() != 4) {
        return err_outcome("ARGS");
    }
    Dataset *a = NULL;
    Dataset *b = NULL;
    if (!get_set(store, args[0], &a)) {
        return err_outcome("NOENT");
    }
    if (!get_set(store, args[1], &b)) {
        return err_outcome("NOENT");
    }
    if (a->cols != b->cols) {
        return err_outcome("COLS");
    }
    long long col = 0;
    if (!parse_int(args[2], col)) {
        return err_outcome("ARGS");
    }
    if (col < 1 || col > a->cols) {
        return err_outcome("RANGE");
    }
    long long k = 0;
    if (!parse_int(args[3], k)) {
        return err_outcome("ARGS");
    }
    if (k < 1 || k > 50) {
        return err_outcome("RANGE");
    }
    Outcome out = rank_by_delta(*a, *b, (int)col, k);
    out.k = k;
    return out;
}
