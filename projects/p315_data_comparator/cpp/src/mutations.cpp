#include "app.hpp"

Outcome cmd_create(Store &store, History &hist, const vector<string> &args) {
    if (args.size() != 2) {
        return err_outcome("ARGS");
    }
    if (!is_name(args[0])) {
        return err_outcome("ARGS");
    }
    long long cols = 0;
    if (!parse_int(args[1], cols)) {
        return err_outcome("ARGS");
    }
    if (cols < 1 || cols > MAX_COLS) {
        return err_outcome("RANGE");
    }
    if (has_set(store, args[0])) {
        return err_outcome("DUP");
    }
    if (store.sets.size() >= (size_t)MAX_SETS) {
        return err_outcome("LIMIT");
    }
    hist.push(store);
    create_set(store, args[0], (int)cols);
    Outcome out = ok_outcome();
    out.name = args[0];
    out.cols = (int)cols;
    return out;
}

Outcome cmd_add(Store &store, History &hist, const vector<string> &args) {
    if (args.size() < 3) {
        return err_outcome("ARGS");
    }
    Dataset *ds = NULL;
    if (!get_set(store, args[0], &ds)) {
        return err_outcome("NOENT");
    }
    long long row_id = 0;
    if (!parse_int(args[1], row_id)) {
        return err_outcome("ARGS");
    }
    if (row_id < 1 || row_id > MAX_ROW_ID) {
        return err_outcome("RANGE");
    }
    if (args.size() != (size_t)(2 + ds->cols)) {
        return err_outcome("ARITY");
    }
    vector<long long> values;
    for (size_t i = 2; i < args.size(); i += 1) {
        long long val = 0;
        if (!parse_int(args[i], val)) {
            return err_outcome("ARGS");
        }
        if (val < VALUE_MIN || val > VALUE_MAX) {
            return err_outcome("RANGE");
        }
        values.push_back(val);
    }
    vector<long long> *existing = NULL;
    if (get_row(*ds, row_id, &existing)) {
        return err_outcome("DUPROW");
    }
    if (ds->rows.size() >= (size_t)MAX_ROWS) {
        return err_outcome("LIMIT");
    }
    hist.push(store);
    add_row(*ds, row_id, values);
    Outcome out = ok_outcome();
    out.name = ds->name;
    out.row = row_id;
    return out;
}

Outcome cmd_set(Store &store, History &hist, const vector<string> &args) {
    if (args.size() != 4) {
        return err_outcome("ARGS");
    }
    Dataset *ds = NULL;
    if (!get_set(store, args[0], &ds)) {
        return err_outcome("NOENT");
    }
    long long row_id = 0;
    if (!parse_int(args[1], row_id)) {
        return err_outcome("ARGS");
    }
    vector<long long> *row = NULL;
    if (!get_row(*ds, row_id, &row)) {
        return err_outcome("NOROW");
    }
    long long col = 0;
    if (!parse_int(args[2], col)) {
        return err_outcome("ARGS");
    }
    if (col < 1 || col > ds->cols) {
        return err_outcome("RANGE");
    }
    long long val = 0;
    if (!parse_int(args[3], val)) {
        return err_outcome("ARGS");
    }
    if (val < VALUE_MIN || val > VALUE_MAX) {
        return err_outcome("RANGE");
    }
    hist.push(store);
    set_cell(*ds, row_id, (int)col, val);
    Outcome out = ok_outcome();
    out.name = ds->name;
    out.row = row_id;
    out.col = (int)col;
    out.val = val;
    return out;
}

Outcome cmd_del(Store &store, History &hist, const vector<string> &args) {
    if (args.size() != 2) {
        return err_outcome("ARGS");
    }
    Dataset *ds = NULL;
    if (!get_set(store, args[0], &ds)) {
        return err_outcome("NOENT");
    }
    long long row_id = 0;
    if (!parse_int(args[1], row_id)) {
        return err_outcome("ARGS");
    }
    vector<long long> *row = NULL;
    if (!get_row(*ds, row_id, &row)) {
        return err_outcome("NOROW");
    }
    hist.push(store);
    del_row(*ds, row_id);
    Outcome out = ok_outcome();
    out.name = ds->name;
    out.row = row_id;
    return out;
}

Outcome cmd_undo(Store &store, History &hist, const vector<string> &args) {
    if (args.size() > 1) {
        return err_outcome("ARGS");
    }
    long long count = 1;
    if (args.size() == 1 && !parse_count(args[0], count)) {
        return err_outcome("RANGE");
    }
    if (count > hist.depth()) {
        return err_outcome("EMPTY");
    }
    long long before = hist.depth();
    hist.undo(store, count);
    Outcome out = ok_outcome();
    out.n = before - hist.depth();
    out.depth = hist.depth();
    return out;
}
