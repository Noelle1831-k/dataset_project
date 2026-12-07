#include "app.h"

static const int RANK_MIN = 1;
static const int RANK_MAX = 200;

int score_of(const Track *track) {
    long long energy = (long long)track->gain * track->dur / 10000;
    int tempo = track->bpm * 2;
    int pitch = track->pitch;
    if (pitch < 0) {
        pitch = -pitch;
    }
    return (int)energy + tempo + pitch * 3;
}

int parse_k(char **args, int nargs, int *k) {
    if (nargs != 1) {
        return 0;
    }
    if (!parse_int(args[0], k)) {
        return 0;
    }
    if (*k < RANK_MIN || *k > RANK_MAX) {
        return 0;
    }
    return 1;
}

static int compare_entries(const RankEntry *left, const RankEntry *right) {
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

int rank_entries(const Store *store, RankEntry *out, int max_out) {
    int indices[STORE_CAP];
    int count = store_sorted_ids(store, indices);
    int used = 0;
    while (used < count && used < max_out) {
        const Track *track = &store->items[indices[used]];
        snprintf(out[used].id, ID_MAX, "%s", track->id);
        out[used].score = score_of(track);
        used += 1;
    }
    int i = 1;
    while (i < used) {
        RankEntry key = out[i];
        int j = i - 1;
        while (j >= 0 && compare_entries(&out[j], &key) > 0) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
        i += 1;
    }
    return used;
}

void render_rank(const RankEntry *entries, int count) {
    printf("RANK %d\n", count);
    int i = 0;
    while (i < count) {
        printf("%s %d\n", entries[i].id, entries[i].score);
        i += 1;
    }
}
