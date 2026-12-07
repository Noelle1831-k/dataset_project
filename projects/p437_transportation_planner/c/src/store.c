#include "app.h"

void store_init(Store *state) {
    memset(state, 0, sizeof(Store));
    state->count = 0;
    state->stamp = 0;
    state->history.count = 0;
}

int store_next_stamp(Store *state) {
    state->stamp += 1;
    return state->stamp;
}

int store_count(const Store *state) {
    return state->count;
}

Route *store_get(Store *state, const char *rid) {
    int index = 0;
    while (index < state->count) {
        if (strcmp(state->items[index].rid, rid) == 0) {
            return &state->items[index];
        }
        index += 1;
    }
    return NULL;
}

const Route *store_get_const(const Store *state, const char *rid) {
    int index = 0;
    while (index < state->count) {
        if (strcmp(state->items[index].rid, rid) == 0) {
            return &state->items[index];
        }
        index += 1;
    }
    return NULL;
}

int store_put(Store *state, const Route *route) {
    if (state->count >= MAX_ROUTES) {
        return -1;
    }
    state->items[state->count] = *route;
    state->items[state->count].rid[MAX_ID_LEN] = '\0';
    state->count += 1;
    return 0;
}

int store_drop(Store *state, const char *rid) {
    int index = 0;
    while (index < state->count) {
        if (strcmp(state->items[index].rid, rid) == 0) {
            state->count -= 1;
            if (index != state->count) {
                state->items[index] = state->items[state->count];
            }
            return 1;
        }
        index += 1;
    }
    return 0;
}
