#include "app.h"

static State snapshots[MAX_HISTORY];
static int history_count = 0;

void record_state(const State *state) {
    if (history_count >= MAX_HISTORY) {
        memmove(&snapshots[0], &snapshots[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(State));
        history_count = MAX_HISTORY - 1;
    }
    snapshots[history_count] = *state;
    history_count += 1;
}

int history_depth(void) {
    return history_count;
}

void undo_command(State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    if (count != 2) {
        snprintf(out, OUT_SIZE, "ERR SYNTAX");
        return;
    }
    int requested = 0;
    if (!parse_uint(tokens[1], 1, MAX_HISTORY, &requested)) {
        snprintf(out, OUT_SIZE, "ERR RANGE");
        return;
    }
    if (history_count == 0) {
        snprintf(out, OUT_SIZE, "ERR UNDO_EMPTY");
        return;
    }
    int done = 0;
    while (done < requested && history_count > 0) {
        history_count -= 1;
        *state = snapshots[history_count];
        done += 1;
    }
    snprintf(out, OUT_SIZE, "UNDONE %d %d", done, history_count);
}
