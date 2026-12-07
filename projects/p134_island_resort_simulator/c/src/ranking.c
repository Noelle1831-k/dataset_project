#include "app.h"

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->income != b->income) {
        return a->income > b->income ? -1 : 1;
    }
    if (a->fid != b->fid) {
        return a->fid < b->fid ? -1 : 1;
    }
    return 0;
}

void cmd_rank(const State *state, char *tokens[], int count) {
    if (!arity(count, 2)) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long k = 0;
    if (!parse_int(tokens[1], 1, 64, &k)) {
        printf("ERR ARG\n");
        return;
    }
    RankRow rows[MAX_FACILITIES];
    int row_count = 0;
    for (int i = 0; i < state->nfac; i += 1) {
        const Facility *f = &state->facilities[i];
        rows[row_count].score = fac_score(f);
        rows[row_count].income = f->income;
        rows[row_count].fid = f->fid;
        rows[row_count].kind = f->kind;
        row_count += 1;
    }
    qsort(rows, row_count, sizeof(RankRow), compare_rows);
    int shown = (k < row_count) ? (int)k : row_count;
    printf("RANK %d\n", shown);
    for (int i = 0; i < shown; i += 1) {
        printf("R %d %lld %s %lld %lld\n", i + 1, rows[i].fid, type_name(rows[i].kind),
               rows[i].score, rows[i].income);
    }
}
