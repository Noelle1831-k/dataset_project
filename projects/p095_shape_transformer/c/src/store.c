#include "app.h"

void state_init(State *state, long long width, long long height) {
    state->cw = width;
    state->ch = height;
    state->count = 0;
    state->hcount = 0;
}

int find_index(const State *state, const char *id) {
    int i;
    for (i = 0; i < state->count; i += 1) {
        if (strcmp(state->shapes[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

long long shape_area(const Shape *shape) {
    long long base = shape->w * shape->h;
    if (strcmp(shape->kind, "rect") == 0) {
        return base;
    }
    if (strcmp(shape->kind, "tri") == 0) {
        return (base + 1) / 2;
    }
    return (3 * base) / 4;
}

void refresh_area(Shape *shape) {
    shape->area = shape_area(shape);
}

int add_shape(State *state, const Shape *shape) {
    if (state->count >= MAX_SHAPES) {
        return 0;
    }
    state->shapes[state->count] = *shape;
    refresh_area(&state->shapes[state->count]);
    state->count += 1;
    return 1;
}

int remove_at(State *state, int index, Shape *removed) {
    int i;
    if (index < 0 || index >= state->count) {
        return 0;
    }
    *removed = state->shapes[index];
    for (i = index + 1; i < state->count; i += 1) {
        state->shapes[i - 1] = state->shapes[i];
    }
    state->count -= 1;
    return 1;
}

int count_kind(const State *state, const char *kind) {
    int total = 0;
    int i;
    for (i = 0; i < state->count; i += 1) {
        if (strcmp(state->shapes[i].kind, kind) == 0) {
            total += 1;
        }
    }
    return total;
}

int kind_index(const char *kind) {
    const char *kinds[3] = {"rect", "circle", "tri"};
    int i;
    for (i = 0; i < 3; i += 1) {
        if (strcmp(kinds[i], kind) == 0) {
            return i;
        }
    }
    return -1;
}
