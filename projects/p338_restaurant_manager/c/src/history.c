#include "app.h"

void record_state(State *state, History *hist) {
    if (hist->count >= MAX_HISTORY) {
        int i;
        for (i = 1; i < MAX_HISTORY; i += 1) {
            hist->snaps[i - 1] = hist->snaps[i];
        }
        hist->count -= 1;
    }
    snapshot(state, &hist->snaps[hist->count]);
    hist->count += 1;
}

void drop_state(History *hist) {
    if (hist->count > 0) {
        hist->count -= 1;
    }
}

int history_depth(const History *hist) {
    return hist->count;
}

void undo_steps(State *state, History *hist, int steps, char *out) {
    int done = 0;
    while (done < steps && hist->count > 0) {
        hist->count -= 1;
        restore(state, &hist->snaps[hist->count]);
        done += 1;
    }
    if (done == 0) {
        strcpy(out, "ERR NO_UNDO");
        return;
    }
    snprintf(out, OUT_CAP, "OK UNDO %d %d", done, state->tick);
}
