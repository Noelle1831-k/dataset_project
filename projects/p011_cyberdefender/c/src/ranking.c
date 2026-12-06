#include "app.h"

int rank_compare(const void *a, const void *b) {
    const RankRow *left = (const RankRow *)a;
    const RankRow *right = (const RankRow *)b;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    return strcmp(left->eid, right->eid);
}

int rank_rows(Store *store, int min_sev, RankRow *rows, int max_rows) {
    Event *filtered[MAX_EVENTS];
    Event *all[MAX_EVENTS];
    char names[MAX_EVENTS][MAX_ID];
    int counts[MAX_EVENTS];
    int filtered_n = 0;
    int all_n = 0;
    int uniq = 0;
    int k = 0;
    int i = 0;
    filtered_n = query_by_severity(store, filtered, MAX_EVENTS, min_sev);
    all_n = query_collect(store, all, MAX_EVENTS);
    uniq = src_counts(all, all_n, names, counts, MAX_EVENTS);
    for (i = 0; i < filtered_n && k < max_rows; i += 1) {
        rows[k].score = risk_hundredths(filtered[i], names, counts, uniq);
        snprintf(rows[k].eid, MAX_ID, "%s", filtered[i]->eid);
        k += 1;
    }
    qsort(rows, (size_t)k, sizeof(RankRow), rank_compare);
    return k;
}

