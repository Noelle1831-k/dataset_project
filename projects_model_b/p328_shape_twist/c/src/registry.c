#include "common.h"

int reg_find(const State *state, const char *id) {
    return srch_find(state->shapes, state->count, id);
}

int reg_add(State *state, const Shape *shape) {
    if (state->count >= MAX_SHAPES) {
        return 0;
    }
    state->shapes[state->count] = *shape;
    state->count++;
    return 1;
}

int reg_remove(State *state, const char *id) {
    int index = reg_find(state, id);
    if (index < 0) {
        return 0;
    }
    for (int move = index; move < state->count - 1; move++) {
        state->shapes[move] = state->shapes[move + 1];
    }
    state->count--;
    return 1;
}

int reg_count(const State *state) {
    return state->count;
}

int reg_used_cells(const State *state) {
    return srch_used_cells(state->shapes, state->count);
}

int reg_collides(const State *state, const int cells[][2], int n,
                 const char *ignore_id) {
    return srch_collides(state->shapes, state->count, cells, n, ignore_id);
}

int reg_sorted_shapes(const State *state, Shape out[MAX_SHAPES]) {
    return srch_sorted(state->shapes, state->count, out);
}
