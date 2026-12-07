#include "app.h"

int query_at_risk(State *state, int minimum_risk, Device **selected, int capacity) {
    int count = 0;
    for (int i = 0; i < state->count; i += 1) {
        if (state->items[i].risk >= minimum_risk && count < capacity) {
            selected[count] = &state->items[i];
            count += 1;
        }
    }
    return count;
}

int query_all(State *state, Device **selected, int capacity) {
    int count = 0;
    for (int i = 0; i < state->count; i += 1) {
        if (count < capacity) {
            selected[count] = &state->items[i];
            count += 1;
        }
    }
    return count;
}

int query_count_status(const State *state, int status) {
    int matched = 0;
    for (int i = 0; i < state->count; i += 1) {
        if (state->items[i].status == status) {
            matched += 1;
        }
    }
    return matched;
}
