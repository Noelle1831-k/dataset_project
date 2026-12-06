#include "app.h"

int history_init(History *hist) {
    hist->count = 0;
    hist->cap = MAX_HISTORY;
    hist->items = (State *)malloc(sizeof(State) * (size_t)MAX_HISTORY);
    if (hist->items == NULL) {
        hist->cap = 0;
        return 0;
    }
    return 1;
}

void history_record(History *hist, const State *state) {
    if (hist->cap == 0) {
        return;
    }
    if (hist->count >= hist->cap) {
        memmove(hist->items, hist->items + 1, sizeof(State) * (size_t)(hist->cap - 1));
        hist->count = hist->cap - 1;
    }
    hist->items[hist->count] = *state;
    hist->count += 1;
}

int history_depth(const History *hist) {
    return hist->count;
}

void history_clear(History *hist) {
    while (hist->count > 0) {
        hist->count -= 1;
    }
}

void history_undo(History *hist, State *state, char *out) {
    if (hist->count == 0) {
        fail_text(out, "EMPTY");
        return;
    }
    hist->count -= 1;
    *state = hist->items[hist->count];
    sprintf(out, "OK UNDO %d", state->tick);
}
