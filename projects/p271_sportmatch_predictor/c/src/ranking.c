#include "app.h"

typedef struct {
    char tid[ID_LEN];
    long long points;
    long long gd;
} RankRow;

static int rank_cmp(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->points != b->points) {
        return a->points > b->points ? -1 : 1;
    }
    if (a->gd != b->gd) {
        return a->gd > b->gd ? -1 : 1;
    }
    return strcmp(a->tid, b->tid);
}

void cmd_rank(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap) {
    (void)hist;
    if (!arg_count(ntokens, 1)) {
        append_line(out, cap, "ERR ARG_COUNT");
        return;
    }
    long long limit = 0;
    if (!parse_nonneg(tokens[1], &limit)) {
        append_line(out, cap, "ERR BAD_INT");
        return;
    }
    RankRow rows[MAX_TEAMS];
    int count = 0;
    for (int i = 0; i < store->team_count; i += 1) {
        const Team *team = &store->teams[i];
        snprintf(rows[count].tid, ID_LEN, "%s", team->tid);
        rows[count].points = 3 * team->w + team->d;
        rows[count].gd = team->gf - team->ga;
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), rank_cmp);
    long long shown = count;
    if (limit < shown) {
        shown = limit;
    }
    append_line(out, cap, "RANK %lld", shown);
    long long pos = 0;
    while (pos < shown) {
        append_line(out, cap, "RANK %lld %s %lld %lld", pos + 1, rows[pos].tid,
            rows[pos].points, rows[pos].gd);
        pos += 1;
    }
}
