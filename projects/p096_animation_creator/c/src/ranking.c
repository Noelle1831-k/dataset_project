#include "app.h"

typedef struct {
    int id;
    long long motion;
} RankRow;

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->motion != b->motion) {
        if (a->motion > b->motion) {
            return -1;
        }
        return 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void cmd_rank(Store *store, char **args, int argc) {
    long long parsed = 0;
    long long shown = 0;
    long long i = 0;
    RankRow rows[MAX_TRACKS];
    int row_count = 0;
    if (argc != 1) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_digit_token(args[0])) {
        printf("ERR TYPE\n");
        return;
    }
    if (!parse_range(args[0], 1, 1000000, &parsed)) {
        printf("ERR RANGE\n");
        return;
    }
    for (i = 0; i < (long long)store->count; i++) {
        rows[row_count].id = store->tracks[i].id;
        rows[row_count].motion = track_motion(&store->tracks[i]);
        row_count++;
    }
    qsort(rows, (size_t)row_count, sizeof(RankRow), compare_rows);
    shown = parsed;
    if (shown > (long long)row_count) {
        shown = (long long)row_count;
    }
    printf("RANK %lld\n", shown);
    for (i = 0; i < shown; i++) {
        printf("R %lld %d %lld\n", i + 1, rows[i].id, rows[i].motion);
    }
}
