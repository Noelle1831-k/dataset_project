#include "app.h"

void history_init(History *hist) {
    hist->frames = NULL;
    hist->depth = 0;
}

void history_clear(History *hist) {
    for (int i = 0; i < hist->depth; i += 1) {
        free(hist->frames[i]);
    }
    free(hist->frames);
    hist->frames = NULL;
    hist->depth = 0;
}

void history_push(History *hist, const State *state) {
    if (hist->depth >= MAX_UNDO) {
        free(hist->frames[0]);
        for (int i = 1; i < hist->depth; i += 1) {
            hist->frames[i - 1] = hist->frames[i];
        }
        hist->depth -= 1;
    }
    State **grown = (State **)realloc(hist->frames, sizeof(State *) * (size_t)(hist->depth + 1));
    if (grown == NULL) {
        return;
    }
    hist->frames = grown;
    State *snapshot = (State *)malloc(sizeof(State));
    if (snapshot == NULL) {
        return;
    }
    *snapshot = *state;
    hist->frames[hist->depth] = snapshot;
    hist->depth += 1;
}

int history_undo(History *hist, State *state) {
    if (hist->depth <= 0) {
        return 0;
    }
    hist->depth -= 1;
    *state = *hist->frames[hist->depth];
    free(hist->frames[hist->depth]);
    return 1;
}

int history_depth(const History *hist) {
    return hist->depth;
}
