#include "app.h"

long long bounty_of(const Monster *mon) {
    return (long long)mon->reward + (long long)mon->threat * 100LL;
}

int rank_cmp(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->bounty != b->bounty) {
        return a->bounty < b->bounty ? 1 : -1;
    }
    if (a->threat != b->threat) {
        return b->threat - a->threat;
    }
    if (a->id != b->id) {
        return a->id - b->id;
    }
    return 0;
}

int rank_rows(const World *w, int limit, RankRow *out) {
    Monster hunted[MAX_CAPACITY];
    int count = hunted_roster(w, hunted);
    for (int i = 0; i < count; i++) {
        out[i].id = hunted[i].id;
        out[i].threat = hunted[i].threat;
        out[i].bounty = bounty_of(&hunted[i]);
    }
    qsort(out, (size_t)count, sizeof(RankRow), rank_cmp);
    if (limit < count) {
        return limit;
    }
    return count;
}

void handle_rank(World *w, char **tokens, int ntok) {
    long long args[1];
    if (!parse_args(tokens, ntok, 1, args)) {
        print_err("ARGS");
        return;
    }
    long long limit = args[0];
    if (!in_range(limit, 1, MAX_UNDO)) {
        print_err("RANGE");
        return;
    }

    RankRow rows[MAX_CAPACITY];
    int count = rank_rows(w, (int)limit, rows);
    printf("TOP %d\n", count);
    for (int i = 0; i < count; i++) {
        printf("R %d %d %lld %d\n", i + 1, rows[i].id, rows[i].bounty, rows[i].threat);
    }
}
