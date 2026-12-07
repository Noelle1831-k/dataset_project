#include "app.h"

int ranked_records(const Record *pool, int n, Record *out, int cap) {
    int written = 0;
    int i;
    for (i = 0; i < n && written < cap; i += 1) {
        out[written] = pool[i];
        written += 1;
    }
    sort_records(out, written);
    return written;
}

int top_k(const Store *store, int k, const char *sport, bool filter_sport,
          Record *out, int cap) {
    Record pool[MAX_RECORDS];
    int n;
    if (filter_sport) {
        n = store_by_sport(store, sport, pool, MAX_RECORDS);
    } else {
        n = store_all(store, pool, MAX_RECORDS);
    }
    int limit = k;
    if (limit > MAX_RECORDS) {
        limit = MAX_RECORDS;
    }
    int written = ranked_records(pool, n, out, cap);
    if (limit < written) {
        written = limit;
    }
    return written;
}

void format_ranking(const Record *rows, int n, char *out, size_t cap) {
    buf_add(out, cap, "TOPK %d", n);
    int pos = 1;
    int i;
    for (i = 0; i < n; i += 1) {
        buf_add(out, cap, "RANK %d %d %d %s", pos, rows[i].id, rows[i].score, rows[i].athlete);
        pos += 1;
    }
}
