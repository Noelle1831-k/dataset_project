#include "app.h"

bool record_better(const Record *left, const Record *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    return left->id < right->id;
}

void sort_records(Record *rows, int n) {
    int i;
    for (i = 1; i < n; i += 1) {
        Record held = rows[i];
        int j = i - 1;
        while (j >= 0 && record_better(&held, &rows[j])) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = held;
    }
}

int scan_range(const Store *store, const char *sport, int lo, int hi, Record *out, int cap) {
    int n = store_by_sport(store, sport, out, cap);
    int keep = 0;
    int i;
    for (i = 0; i < n; i += 1) {
        if (out[i].score >= lo && out[i].score <= hi) {
            out[keep] = out[i];
            keep += 1;
        }
    }
    sort_records(out, keep);
    return keep;
}

void format_listing(const Record *hits, int n, char *out, size_t cap) {
    buf_add(out, cap, "COUNT %d", n);
    int i;
    for (i = 0; i < n; i += 1) {
        buf_add(out, cap, "REC %d %s %s %d %d", hits[i].id, hits[i].athlete,
                hits[i].sport, hits[i].score, hits[i].frames);
    }
}

void collect_scores(const Record *records, int n, int *scores) {
    int i;
    for (i = 0; i < n; i += 1) {
        scores[i] = records[i].score;
    }
}
