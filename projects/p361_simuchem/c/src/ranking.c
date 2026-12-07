#include "app.h"

long long key_value(const RunRecord *rec, const char *key) {
    if (strcmp(key, "RATE") == 0) {
        return (long long)rec->rate;
    }
    if (strcmp(key, "YIELD") == 0) {
        return (long long)rec->yield_pct;
    }
    if (strcmp(key, "ACTIVATION") == 0) {
        return (long long)rec->activation;
    }
    if (strcmp(key, "DELTA") == 0) {
        return (long long)rec->delta_e;
    }
    return 0;
}

static int compare_rank(const void *a, const void *b) {
    const RankPair *pa = (const RankPair *)a;
    const RankPair *pb = (const RankPair *)b;
    if (pa->value > pb->value) {
        return -1;
    }
    if (pa->value < pb->value) {
        return 1;
    }
    if (pa->rec.run_id < pb->rec.run_id) {
        return -1;
    }
    if (pa->rec.run_id > pb->rec.run_id) {
        return 1;
    }
    return 0;
}

int sort_desc(Store *st, const char *key, RankPair *out, int cap) {
    int n = st->run_count;
    if (n > cap) {
        n = cap;
    }
    int i = 0;
    while (i < n) {
        out[i].value = key_value(&st->runs[i], key);
        out[i].rec = st->runs[i];
        i += 1;
    }
    qsort(out, (size_t)n, sizeof(RankPair), compare_rank);
    return n;
}

int top_k(Store *st, int k, const char *key, RankEntry *out, int cap) {
    static RankPair pairs[MAX_RUNS];
    int total = sort_desc(st, key, pairs, MAX_RUNS);
    int limit = k;
    if (limit > total) {
        limit = total;
    }
    if (limit > cap) {
        limit = cap;
    }
    int pos = 1;
    int idx = 0;
    while (idx < limit) {
        out[idx].position = pos;
        out[idx].run_id = pairs[idx].rec.run_id;
        out[idx].value = pairs[idx].value;
        pos += 1;
        idx += 1;
    }
    return limit;
}
