#include "app.h"

#include <stdarg.h>

void out_append(char *out, int cap, const char *fmt, ...) {
    int used = (int)strlen(out);
    if (used >= cap - 2) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    int written = vsnprintf(out + used, (size_t)(cap - used), fmt, args);
    va_end(args);
    if (written < 0) {
        out[used] = '\0';
        return;
    }
    int end = used + written;
    if (end > cap - 2) {
        end = cap - 2;
    }
    out[end] = '\n';
    out[end + 1] = '\0';
}

void state_init(State *state) {
    state->budget = 0;
    state->tick = 0;
    state->roster_count = 0;
    state->match_count = 0;
    state->log_count = 0;
    state->history_count = 0;
}

void state_reset(State *state, int budget) {
    state->budget = budget;
    state->tick = 0;
    state->roster_count = 0;
    state->match_count = 0;
    state->log_count = 0;
    state->history_count = 0;
}

int find_athlete(State *state, int aid) {
    for (int index = 0; index < state->roster_count; index += 1) {
        if (state->roster[index].id == aid) {
            return index;
        }
    }
    return -1;
}

bool add_athlete(State *state, const Athlete *athlete) {
    if (state->roster_count >= CAPACITY) {
        return false;
    }
    state->roster[state->roster_count] = *athlete;
    state->roster_count += 1;
    return true;
}

bool remove_athlete(State *state, int aid) {
    int slot = find_athlete(state, aid);
    if (slot < 0) {
        return false;
    }
    for (int index = slot; index < state->roster_count - 1; index += 1) {
        state->roster[index] = state->roster[index + 1];
    }
    state->roster_count -= 1;
    return true;
}

int total_skill(const State *state) {
    int total = 0;
    for (int index = 0; index < state->roster_count; index += 1) {
        total += state->roster[index].skill;
    }
    return total;
}

int total_spent(const State *state) {
    int spent = 0;
    for (int index = 0; index < state->roster_count; index += 1) {
        spent += state->roster[index].cost;
    }
    return spent;
}

void copy_roster(const State *state, Athlete *dst, int *count) {
    for (int index = 0; index < state->roster_count; index += 1) {
        dst[index] = state->roster[index];
    }
    *count = state->roster_count;
}
