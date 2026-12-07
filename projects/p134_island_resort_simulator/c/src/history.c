#include "app.h"

static Snapshot snapshots[MAX_HISTORY];
static int depth = 0;

void history_reset(void) {
    depth = 0;
}

void history_push(const State *state) {
    if (depth >= MAX_HISTORY) {
        memmove(&snapshots[0], &snapshots[1], sizeof(Snapshot) * (MAX_HISTORY - 1));
        depth = MAX_HISTORY - 1;
    }
    snapshots[depth].state = *state;
    depth += 1;
}

bool history_undo(State *state, int count) {
    if (count < 1 || count > depth) {
        return false;
    }
    State snap = snapshots[depth - count].state;
    depth -= count;
    *state = snap;
    return true;
}

void cmd_undo(State *state, char *tokens[], int count) {
    if (count > 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long amount = 1;
    if (count == 2 && !parse_int(tokens[1], 1, 50, &amount)) {
        printf("ERR ARG\n");
        return;
    }
    if (!history_undo(state, (int)amount)) {
        printf("ERR VOID\n");
        return;
    }
    printf("OK UNDO %lld %lld %d\n", amount, state->capital, state->day);
}
