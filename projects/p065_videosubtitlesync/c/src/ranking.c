#include "app.h"

typedef struct {
    const char *tid;
    int cues;
    long long total;
} RankRow;

static int row_compare(const void *left_ptr, const void *right_ptr) {
    const RankRow *left = (const RankRow *)left_ptr;
    const RankRow *right = (const RankRow *)right_ptr;
    if (left->cues != right->cues) {
        return left->cues > right->cues ? -1 : 1;
    }
    if (left->total != right->total) {
        return left->total > right->total ? -1 : 1;
    }
    return strcmp(left->tid, right->tid);
}

static int build_rows(Store *store, RankRow *rows) {
    Track *active[MAX_TRACKS];
    int count = store_active_tracks(store, active);
    for (int i = 0; i < count; i += 1) {
        rows[i].tid = active[i]->tid;
        rows[i].cues = active[i]->cue_count;
        long long total = 0;
        for (int j = 0; j < active[i]->cue_count; j += 1) {
            total += effective_duration(active[i], &active[i]->cues[j]);
        }
        rows[i].total = total;
    }
    return count;
}

void cmd_top(Store *store, TokenList *args) {
    if (args->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    long long limit = 0;
    if (!parse_bounded(args->items[0], 1, 100, &limit)) {
        printf("ERR ARGS\n");
        return;
    }
    RankRow rows[MAX_TRACKS];
    int count = build_rows(store, rows);
    qsort(rows, (size_t)count, sizeof(RankRow), row_compare);
    int picked = count;
    if (picked > (int)limit) {
        picked = (int)limit;
    }
    printf("TOP %d\n", picked);
    for (int i = 0; i < picked; i += 1) {
        printf("T %s %d %lld\n", rows[i].tid, rows[i].cues, rows[i].total);
    }
    printf("END\n");
}
