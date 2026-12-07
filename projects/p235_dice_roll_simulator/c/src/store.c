#include "app.h"

State *state_new(void) {
    State *st = (State *)calloc(1, sizeof(State));
    if (st == NULL) {
        fprintf(stderr, "allocation failure\n");
        exit(1);
    }
    st->rng = 1;
    st->next_id = 1;
    return st;
}

void state_reset(State *st, int dice, int sides, int seed) {
    st->ready = true;
    st->dice = dice;
    st->sides = sides;
    st->seed = seed;
    st->rng = (seed == 0) ? 1 : seed;
    st->nrolls = 0;
    st->next_id = 1;
    st->nhistory = 0;
    st->nactions = 0;
    st->undos = 0;
    st->action_seq = 0;
}

int next_value(State *st) {
    st->rng = (st->rng * 48271LL) % 2147483647LL;
    return (int)(st->rng % st->sides) + 1;
}

int find_roll(State *st, int rid) {
    int idx = 0;
    while (idx < st->nrolls) {
        if (st->rolls[idx].id == rid) {
            return idx;
        }
        idx += 1;
    }
    return -1;
}
