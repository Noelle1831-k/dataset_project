#include "app.hpp"

Store new_store() {
    Store store;
    return store;
}

bool get_set(Store &store, const string &name, Dataset **out) {
    map<string, Dataset>::iterator it = store.sets.find(name);
    if (it == store.sets.end()) {
        return false;
    }
    *out = &it->second;
    return true;
}

bool has_set(Store &store, const string &name) {
    return store.sets.find(name) != store.sets.end();
}

Dataset &create_set(Store &store, const string &name, int cols) {
    Dataset ds;
    ds.name = name;
    ds.cols = cols;
    store.sets[name] = ds;
    store.seq += 1;
    return store.sets[name];
}

bool get_row(Dataset &ds, long long row_id, vector<long long> **out) {
    map<long long, vector<long long> >::iterator it = ds.rows.find(row_id);
    if (it == ds.rows.end()) {
        return false;
    }
    *out = &it->second;
    return true;
}

void add_row(Dataset &ds, long long row_id, const vector<long long> &vals) {
    ds.rows[row_id] = vals;
}

void set_cell(Dataset &ds, long long row_id, int col, long long val) {
    vector<long long> &row = ds.rows[row_id];
    row[col - 1] = val;
}

bool del_row(Dataset &ds, long long row_id) {
    map<long long, vector<long long> >::iterator it = ds.rows.find(row_id);
    if (it == ds.rows.end()) {
        return false;
    }
    ds.rows.erase(it);
    return true;
}
