#include "algo.h"

#include <string.h>

typedef char SrcKeys[MAX_EVENTS][MAX_ID_LEN + 1];

double base_weight(int sev) {
    return 10.0 * (double)sev * (double)(1 + sev) / 2.0;
}

int src_lookup(const char keys[][MAX_ID_LEN + 1], int nkeys, const char *src) {
    int i = 0;
    while (i < nkeys) {
        if (strcmp(keys[i], src) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int src_counts(const Event *evs, int n, int *out, char keys[][MAX_ID_LEN + 1]) {
    int nkeys = 0;
    for (int i = 0; i < n; i++) {
        int slot = src_lookup((const char (*)[MAX_ID_LEN + 1])keys, nkeys, evs[i].src);
        if (slot >= 0) {
            out[slot] += 1;
            continue;
        }
        if (nkeys >= MAX_EVENTS) {
            break;
        }
        memcpy(keys[nkeys], evs[i].src, sizeof(evs[i].src));
        out[nkeys] = 1;
        nkeys += 1;
    }
    return nkeys;
}

double risk_score(const Event *ev, const int *counts, const char keys[][MAX_ID_LEN + 1], int nkeys) {
    double score = base_weight(ev->sev) + (double)(ev->count * 2) + (100 - ev->conf) / 10.0;
    int slot = src_lookup(keys, nkeys, ev->src);
    if (slot >= 0 && counts[slot] >= 3) {
        score *= 1.05;
    }
    return score > 200.0 ? 200.0 : score;
}

void score_table(const Event *evs, int n, double *scores, int *counts, SrcKeys keys) {
    int nkeys = src_counts(evs, n, counts, (char (*)[MAX_ID_LEN + 1])keys);
    for (int i = 0; i < n; i++) {
        scores[i] = risk_score(&evs[i], counts, (const char (*)[MAX_ID_LEN + 1])keys, nkeys);
    }
}

const char *level_of(double score) {
    if (score < 40) {
        return "LOW";
    }
    if (score < 90) {
        return "MOD";
    }
    if (score < 140) {
        return "HIGH";
    }
    return "CRIT";
}

void sort_rows(RankRow *rows, int n, const Event *evs) {
    for (int i = 1; i < n; i++) {
        RankRow key = rows[i];
        int j = i - 1;
        while (j >= 0 && (rows[j].score < key.score ||
                          (rows[j].score == key.score && strcmp(evs[rows[j].idx].eid, evs[key.idx].eid) > 0))) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
}

int ranked(const Event *evs, int n, int min_sev, RankRow *rows, int cap) {
    int counts[MAX_EVENTS];
    double scores[MAX_EVENTS];
    SrcKeys keys;
    score_table(evs, n, scores, counts, keys);
    int produced = 0;
    for (int i = 0; i < n && produced < cap; i++) {
        if (evs[i].sev < min_sev) {
            continue;
        }
        rows[produced].score = scores[i];
        rows[produced].idx = i;
        produced += 1;
    }
    sort_rows(rows, produced, evs);
    return produced;
}

Stats aggregate(const Event *evs, int n) {
    Stats st = {n, 0.0, 0.0, 0.0, 0};
    if (n <= 0) {
        return st;
    }
    int counts[MAX_EVENTS];
    double scores[MAX_EVENTS];
    SrcKeys keys;
    score_table(evs, n, scores, counts, keys);
    double total = 0.0;
    double hi = scores[0];
    double lo = scores[0];
    for (int i = 0; i < n; i++) {
        total += scores[i];
        hi = scores[i] > hi ? scores[i] : hi;
        lo = scores[i] < lo ? scores[i] : lo;
    }
    st.avg = total / (double)n;
    st.max_score = hi;
    st.min_score = lo;
    st.srcs = src_counts(evs, n, counts, (char (*)[MAX_ID_LEN + 1])keys);
    return st;
}

int bump_count(Event *ev) {
    if (ev->count < COUNT_CAP) {
        ev->count += 1;
    }
    return ev->count;
}

int apply_batch(Event *evs, int n, const char *mode, const char *src, int k) {
    int changed = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(evs[i].src, src) != 0) {
            continue;
        }
        int next = evs[i].conf + (strcmp(mode, "rise") == 0 ? k : -k);
        evs[i].conf = next < 0 ? 0 : (next > 100 ? 100 : next);
        bump_count(&evs[i]);
        changed += 1;
    }
    return changed;
}
