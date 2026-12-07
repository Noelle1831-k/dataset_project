#include "app.h"

void store_init(State *state) {
    state->count = 0;
    state->history_count = 0;
}

Shape shape_make(long long id, long long layer, long long x, long long y, long long w, long long h, long long color, long long opacity) {
    Shape shape;
    shape.id = id;
    shape.layer = layer;
    shape.x = x;
    shape.y = y;
    shape.w = w;
    shape.h = h;
    shape.color = color;
    shape.opacity = opacity;
    return shape;
}

long long shape_area(const Shape *shape) {
    return shape->w * shape->h;
}

int store_find(const State *state, long long id) {
    for (size_t index = 0; index < state->count; index += 1) {
        if (state->shapes[index].id == id) {
            return (int)index;
        }
    }
    return -1;
}

Shape *store_get(State *state, long long id) {
    int index = store_find(state, id);
    if (index < 0) {
        return NULL;
    }
    return &state->shapes[(size_t)index];
}

bool store_insert(State *state, size_t index, const Shape *shape) {
    if (state->count >= MAX_SHAPES || index > state->count) {
        return false;
    }
    size_t position = state->count;
    while (position > index) {
        state->shapes[position] = state->shapes[position - 1];
        position -= 1;
    }
    state->shapes[index] = *shape;
    state->count += 1;
    return true;
}

bool store_remove(State *state, size_t index) {
    if (index >= state->count) {
        return false;
    }
    size_t position = index;
    while (position + 1 < state->count) {
        state->shapes[position] = state->shapes[position + 1];
        position += 1;
    }
    state->count -= 1;
    return true;
}
