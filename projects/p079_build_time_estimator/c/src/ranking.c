#include "app.h"

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->elapsed < b->elapsed) {
        return -1;
    }
    if (a->elapsed > b->elapsed) {
        return 1;
    }
    return strcmp(a->id, b->id);
}

void cmd_rank(Store *store, char *args[], int nargs, char *out, int cap) {
    ll max_total = 0;
    ll limit = 0;
    if (nargs != 2 || !parse_nonneg(args[0], &max_total) ||
        !parse_nonneg(args[1], &limit)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    RankRow rows[MAX_ITEMS];
    int count = filter_by_limit(store, max_total, rows, MAX_ITEMS);
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rows);
    int keep = (limit < (ll)count) ? (int)limit : count;
    if (keep == 0) {
        snprintf(out, (size_t)cap, "OK RANK 0");
        return;
    }
    int used = snprintf(out, (size_t)cap, "OK RANK %d", keep);
    int index = 0;
    while (index < keep) {
        int room = cap - used;
        if (room <= 0) {
            break;
        }
        used += snprintf(out + used, (size_t)room, " %s:%lld", rows[index].id,
                         rows[index].elapsed);
        index++;
    }
}
