#include "app.h"

void push_history(State *state, const Action *action) {
    if (state->history_count >= MAX_HISTORY) {
        memmove(&state->history[0], &state->history[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(Action));
        state->history_count = MAX_HISTORY - 1;
    }
    state->history[state->history_count] = *action;
    state->history_count += 1;
}

void cmd_undo(State *state, char **args, int argc) {
    long long count = 0;
    long long done = 0;
    Action action;
    int index = -1;
    if (argc != 1) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_integer(args[0], &count) || count < 1LL) {
        printf("ERR ARG\n");
        return;
    }
    if (state->history_count == 0) {
        printf("ERR HISTORY\n");
        return;
    }
    while (done < count && state->history_count > 0) {
        state->history_count -= 1;
        action = state->history[state->history_count];
        if (action.kind == ACTION_ADD) {
            state_remove(state, action.id);
        } else if (action.kind == ACTION_UPDATE) {
            index = state_find(state, action.id);
            if (index >= 0) {
                record_set(&state->records[index], action.field,
                           action.old_value);
            }
        } else if (action.kind == ACTION_DELETE) {
            state_put(state, &action.saved);
        }
        done += 1;
    }
    printf("OK UNDO %lld\n", done);
}
