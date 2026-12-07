#include "app.h"

void store_init(Store *state) {
    state->count = 0;
    state->hcount = 0;
}

void copy_body(Body *target, const Body *source) {
    strcpy(target->id, source->id);
    strcpy(target->name, source->name);
    strcpy(target->type, source->type);
    target->dist = source->dist;
    target->radius = source->radius;
    target->moons = source->moons;
}

int find_body(Store *state, const char *body_id) {
    for (int index = 0; index < state->count; index += 1) {
        if (strcmp(state->items[index].id, body_id) == 0) {
            return index;
        }
    }
    return -1;
}

int insert_body(Store *state, const Body *body) {
    if (find_body(state, body->id) >= 0) {
        return 0;
    }
    if (state->count >= MAX_BODIES) {
        return 0;
    }
    copy_body(&state->items[state->count], body);
    state->count += 1;
    return 1;
}

int remove_body(Store *state, const char *body_id) {
    int index = find_body(state, body_id);
    if (index < 0) {
        return 0;
    }
    for (int move = index; move < state->count - 1; move += 1) {
        copy_body(&state->items[move], &state->items[move + 1]);
    }
    state->count -= 1;
    return 1;
}

int upsert_body(Store *state, const Body *body) {
    int index = find_body(state, body->id);
    if (index >= 0) {
        copy_body(&state->items[index], body);
        return 1;
    }
    if (state->count >= MAX_BODIES) {
        return 0;
    }
    copy_body(&state->items[state->count], body);
    state->count += 1;
    return 1;
}

int body_score(const Body *body) {
    return body->radius * 3 + body->moons * 50 - body->dist;
}
