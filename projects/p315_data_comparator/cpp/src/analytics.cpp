#include "app.hpp"

long long abs_int(long long x) {
    return x < 0 ? -x : x;
}

long long trunc_div(long long num, long long den) {
    if (den == 0) {
        return 0;
    }
    if (num < 0) {
        return -((-num) / den);
    }
    return num / den;
}

void row_overlap(Dataset &a, Dataset &b, vector<long long> &common,
                 long long &miss_a, long long &miss_b) {
    miss_a = 0;
    miss_b = 0;
    for (map<long long, vector<long long> >::iterator it = a.rows.begin();
         it != a.rows.end(); ++it) {
        if (b.rows.find(it->first) != b.rows.end()) {
            common.push_back(it->first);
        } else {
            miss_a += 1;
        }
    }
    for (map<long long, vector<long long> >::iterator it = b.rows.begin();
         it != b.rows.end(); ++it) {
        if (a.rows.find(it->first) == a.rows.end()) {
            miss_b += 1;
        }
    }
}

void col_delta(Dataset &a, Dataset &b, int col,
               const vector<long long> &ids, long long &diffs,
               long long &delta, long long &peak) {
    diffs = 0;
    delta = 0;
    peak = 0;
    for (size_t i = 0; i < ids.size(); i += 1) {
        long long rid = ids[i];
        long long dist = abs_int(a.rows[rid][col - 1] - b.rows[rid][col - 1]);
        if (dist == 0) {
            continue;
        }
        diffs += 1;
        delta += dist;
        if (dist > peak) {
            peak = dist;
        }
    }
}

Stats stats_of(Dataset &ds) {
    Stats st;
    st.rows = (long long)ds.rows.size();
    st.cols = ds.cols;
    st.cells = st.rows * ds.cols;
    set<long long> seen;
    bool first = true;
    for (map<long long, vector<long long> >::iterator it = ds.rows.begin();
         it != ds.rows.end(); ++it) {
        for (size_t j = 0; j < it->second.size(); j += 1) {
            long long val = it->second[j];
            if (first) {
                st.minv = val;
                st.maxv = val;
                first = false;
            } else if (val < st.minv) {
                st.minv = val;
            } else if (val > st.maxv) {
                st.maxv = val;
            }
            st.sum += val;
            seen.insert(val);
        }
    }
    st.mean = trunc_div(st.sum, st.cells);
    st.distinct = (long long)seen.size();
    return st;
}

Outcome cmd_stats(Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        return err_outcome("ARGS");
    }
    Dataset *ds = NULL;
    if (!get_set(store, args[0], &ds)) {
        return err_outcome("NOENT");
    }
    Outcome out = ok_outcome();
    out.stats = stats_of(*ds);
    return out;
}
