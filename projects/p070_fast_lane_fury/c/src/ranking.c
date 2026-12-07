#include "app.h"

static int compare_rows(const void *pa, const void *pb) {
    const RaceResult *left = (const RaceResult *)pa;
    const RaceResult *right = (const RaceResult *)pb;
    if (left->ms != right->ms) {
        return left->ms < right->ms ? -1 : 1;
    }
    int cmp = strcmp(left->car, right->car);
    if (cmp != 0) {
        return cmp;
    }
    if (left->seq != right->seq) {
        return left->seq < right->seq ? -1 : 1;
    }
    return 0;
}

void sort_rows(RaceResult *rows, int count) {
    if (count > 1) {
        qsort(rows, (size_t)count, sizeof(RaceResult), compare_rows);
    }
}

int rank_track(const State *state, const char *track, int limit,
               RaceResult *out, int max_out) {
    int count = 0;
    int i = 0;
    while (i < state->result_count) {
        if (strcmp(state->results[i].track, track) == 0) {
            if (count >= max_out) {
                break;
            }
            out[count] = state->results[i];
            count += 1;
        }
        i += 1;
    }
    sort_rows(out, count);
    if (count > limit) {
        count = limit;
    }
    return count;
}

int clamp_limit(int value) {
    if (value < 1) {
        return 1;
    }
    if (value > MAX_LIMIT) {
        return MAX_LIMIT;
    }
    return value;
}
