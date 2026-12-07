#include "app.h"

ll abs_int(ll x) {
    return x < 0 ? -x : x;
}

ll trunc_div(ll num, ll den) {
    if (den == 0) {
        return 0;
    }
    if (num < 0) {
        return -((-num) / den);
    }
    return num / den;
}

void row_overlap(const Dataset *a, const Dataset *b, ll *common, int *ncommon,
                 ll *miss_a, ll *miss_b) {
    *ncommon = 0;
    *miss_a = 0;
    *miss_b = 0;
    for (int i = 0; i < a->nrows; i += 1) {
        if (get_row((Dataset *)b, a->rows[i].id) != NULL) {
            common[*ncommon] = a->rows[i].id;
            *ncommon += 1;
        } else {
            *miss_a += 1;
        }
    }
    for (int i = 0; i < b->nrows; i += 1) {
        if (get_row((Dataset *)a, b->rows[i].id) == NULL) {
            *miss_b += 1;
        }
    }
}

void col_delta(const Dataset *a, const Dataset *b, int col, const ll *ids,
               int nids, ll *diffs, ll *delta, ll *peak) {
    *diffs = 0;
    *delta = 0;
    *peak = 0;
    for (int i = 0; i < nids; i += 1) {
        Row *ra = get_row((Dataset *)a, ids[i]);
        Row *rb = get_row((Dataset *)b, ids[i]);
        ll dist = abs_int(ra->v[col - 1] - rb->v[col - 1]);
        if (dist == 0) {
            continue;
        }
        *diffs += 1;
        *delta += dist;
        if (dist > *peak) {
            *peak = dist;
        }
    }
}

Stats stats_of(const Dataset *ds) {
    Stats st;
    memset(&st, 0, sizeof(st));
    st.rows = (ll)ds->nrows;
    st.cols = ds->cols;
    st.cells = st.rows * ds->cols;
    ll seen[MAX_ROWS * MAX_COLS];
    int nseen = 0;
    bool first = true;
    for (int i = 0; i < ds->nrows; i += 1) {
        for (int j = 0; j < ds->cols; j += 1) {
            ll val = ds->rows[i].v[j];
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
            bool dup = false;
            for (int s = 0; s < nseen; s += 1) {
                if (seen[s] == val) {
                    dup = true;
                    break;
                }
            }
            if (!dup) {
                seen[nseen] = val;
                nseen += 1;
            }
        }
    }
    st.mean = trunc_div(st.sum, st.cells);
    st.distinct = (ll)nseen;
    return st;
}
