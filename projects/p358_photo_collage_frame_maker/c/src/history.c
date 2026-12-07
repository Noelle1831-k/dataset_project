#include "app.h"

void history_init(History *hist, int depth) {
    hist->depth = depth;
    hist->count = 0;
    hist->stack = NULL;
    if (depth > 0) {
        hist->stack = (State *)malloc(sizeof(State) * (size_t)depth);
        if (hist->stack == NULL) {
            hist->depth = 0;
        }
    }
}

void history_push(History *hist, const State *state) {
    if (hist->depth <= 0 || hist->stack == NULL) {
        return;
    }
    if (hist->count >= hist->depth) {
        memmove(&hist->stack[0], &hist->stack[1],
                sizeof(State) * (size_t)(hist->depth - 1));
        hist->count = hist->depth - 1;
    }
    state_clone(&hist->stack[hist->count], state);
    hist->count++;
}

bool history_last(const History *hist, State *out) {
    if (hist->count <= 0 || hist->stack == NULL) {
        return false;
    }
    state_clone(out, &hist->stack[hist->count - 1]);
    return true;
}

bool history_pop(History *hist) {
    if (hist->count <= 0) {
        return false;
    }
    hist->count--;
    return true;
}

int history_size(const History *hist) {
    return hist->count;
}

bool history_is_empty(const History *hist) {
    return hist->count == 0;
}
