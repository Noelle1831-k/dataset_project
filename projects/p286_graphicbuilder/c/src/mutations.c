#include "app.h"

#define LIMIT 1000000

static bool valid_id(long long id) {
    return id > 0;
}

static bool valid_geometry(long long x, long long y, long long w, long long h, long long color, long long opacity) {
    if (!in_range(x, -LIMIT, LIMIT) || !in_range(y, -LIMIT, LIMIT)) {
        return false;
    }
    if (!in_range(w, 1, LIMIT) || !in_range(h, 1, LIMIT)) {
        return false;
    }
    if (!in_range(color, 0, 255) || !in_range(opacity, 1, 1000)) {
        return false;
    }
    return true;
}

void mutation_add(State *state, char **args, int count) {
    long long values[8];
    if (!parse_args(args, count, values, 8)) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long id = values[0];
    long long layer = values[1];
    long long x = values[2];
    long long y = values[3];
    long long w = values[4];
    long long h = values[5];
    long long color = values[6];
    long long opacity = values[7];
    if (!valid_id(id) || !in_range(layer, 0, 9)) {
        printf("ERR DOMAIN\n");
        return;
    }
    if (!valid_geometry(x, y, w, h, color, opacity)) {
        printf("ERR DOMAIN\n");
        return;
    }
    if (store_find(state, id) >= 0) {
        printf("ERR EXISTS\n");
        return;
    }
    if (state->count >= MAX_SHAPES) {
        printf("ERR FULL\n");
        return;
    }
    record_add(state, id);
    Shape shape = shape_make(id, layer, x, y, w, h, color, opacity);
    store_insert(state, state->count, &shape);
    printf("OK %lld\n", id);
}

void mutation_set(State *state, char **args, int count) {
    long long values[7];
    if (!parse_args(args, count, values, 7)) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long id = values[0];
    long long x = values[1];
    long long y = values[2];
    long long w = values[3];
    long long h = values[4];
    long long color = values[5];
    long long opacity = values[6];
    if (!valid_id(id)) {
        printf("ERR DOMAIN\n");
        return;
    }
    if (!valid_geometry(x, y, w, h, color, opacity)) {
        printf("ERR DOMAIN\n");
        return;
    }
    Shape *shape = store_get(state, id);
    if (shape == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    record_update(state, shape);
    shape->x = x;
    shape->y = y;
    shape->w = w;
    shape->h = h;
    shape->color = color;
    shape->opacity = opacity;
    printf("OK %lld\n", id);
}

void mutation_del(State *state, char **args, int count) {
    long long values[1];
    if (!parse_args(args, count, values, 1)) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long id = values[0];
    if (!valid_id(id)) {
        printf("ERR DOMAIN\n");
        return;
    }
    int index = store_find(state, id);
    if (index < 0) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    Shape before = state->shapes[(size_t)index];
    record_delete(state, (size_t)index, &before);
    store_remove(state, (size_t)index);
    printf("OK %lld\n", id);
}
