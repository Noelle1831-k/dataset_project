#include "app.h"

typedef struct {
    ll score;
    int index;
} RankRow;

static const State *g_rank_state = NULL;

static ll score_of(const Employee *rec) {
    ll den = rec->salary + 1;
    ll num = rec->skill * rec->skill * 100;
    if (den <= 0) {
        return 0;
    }
    return num / den;
}

static int cmp_rank(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    const Employee *ea = &g_rank_state->employees[a->index];
    const Employee *eb = &g_rank_state->employees[b->index];
    if (a->score != b->score) {
        if (a->score > b->score) {
            return -1;
        }
        return 1;
    }
    if (ea->skill != eb->skill) {
        if (ea->skill > eb->skill) {
            return -1;
        }
        return 1;
    }
    if (ea->salary != eb->salary) {
        if (ea->salary < eb->salary) {
            return -1;
        }
        return 1;
    }
    if (ea->id < eb->id) {
        return -1;
    }
    if (ea->id > eb->id) {
        return 1;
    }
    return 0;
}

int rank_top(State *state, const Tokens *toks, Buffer *out) {
    ll k = 0;
    RankRow rows[MAX_EMPLOYEES];
    int count = 0;
    int i = 0;
    int emitted = 0;
    if (!need(toks, 2)) {
        return 0;
    }
    if (!arg_range(toks, 1, 1, 1000, &k)) {
        return 0;
    }
    for (i = 0; i < state->emp_count; i++) {
        rows[count].index = i;
        rows[count].score = score_of(&state->employees[i]);
        count += 1;
    }
    g_rank_state = state;
    qsort(rows, (size_t)count, sizeof(RankRow), cmp_rank);
    g_rank_state = NULL;
    i = 0;
    while (i < count && emitted < (int)k) {
        const Employee *rec = &state->employees[rows[i].index];
        buf_add(out, "TOP %d %d %s %lld", emitted + 1, rec->id, rec->name, rows[i].score);
        emitted += 1;
        i += 1;
    }
    buf_add(out, "END %d", emitted);
    return 1;
}
