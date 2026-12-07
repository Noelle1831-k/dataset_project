#include "app.h"

int track_score(const Track *track) {
    return compute_metrics(track).complexity;
}

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->length != b->length) {
        return a->length < b->length ? -1 : 1;
    }
    return strcmp(a->tid, b->tid);
}

int ordered_tracks(Store *store, RankRow *rows, int max_rows) {
    int total = 0;
    int i = 0;
    while (i < store->order_count && total < max_rows) {
        Track *track = store_get(store, store->order[i]);
        if (track != NULL) {
            rows[total].score = track_score(track);
            rows[total].length = track->len;
            memcpy(rows[total].tid, track->tid, ID_MAX);
            total += 1;
        }
        i += 1;
    }
    qsort(rows, (size_t)total, sizeof(RankRow), compare_rows);
    return total;
}

void cmd_rank(Store *store, char tokens[][TOKEN_MAX], int count) {
    if (count - 1 != 1) {
        printf("ERR ARG\n");
        return;
    }
    long long k = 0;
    if (!parse_int_strict(tokens[1], &k)) {
        printf("ERR ARG\n");
        return;
    }
    if (k < 1 || k > 50) {
        printf("ERR ARG\n");
        return;
    }
    RankRow rows[MAX_TRACKS];
    int total = ordered_tracks(store, rows, MAX_TRACKS);
    int limit = (int)k;
    if (limit > total) {
        limit = total;
    }
    printf("RANK %d\n", limit);
    int position = 0;
    while (position < limit) {
        printf("%d %s %d %d\n", position + 1, rows[position].tid,
               rows[position].score, rows[position].length);
        position += 1;
    }
    printf("END\n");
}
