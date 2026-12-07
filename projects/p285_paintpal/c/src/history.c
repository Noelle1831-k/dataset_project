#include "app.h"

void pp_record(Store *state, int kind, const char *id, const Item *previous) {
    Action *action = NULL;
    if (state->history_count >= PP_MAX_HISTORY) {
        memmove(&state->history[0], &state->history[1],
                (size_t)(PP_MAX_HISTORY - 1) * sizeof(Action));
        state->history_count -= 1;
    }
    action = &state->history[state->history_count];
    action->kind = kind;
    snprintf(action->id, PP_ID_SIZE, "%s", id);
    action->has_previous = previous != NULL ? 1 : 0;
    if (previous != NULL) {
        action->previous = *previous;
    }
    state->history_count += 1;
}

void pp_undo(Store *state) {
    Action action;
    const char *name = "ADD";
    if (state->history_count == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    action = state->history[state->history_count - 1];
    state->history_count -= 1;
    if (action.kind == PP_ACTION_ADD) {
        pp_remove_item(state, action.id);
    } else if (action.kind == PP_ACTION_UPDATE) {
        name = "UPDATE";
        if (action.has_previous) {
            pp_replace_item(state, &action.previous);
        }
    } else {
        name = "DELETE";
        if (action.has_previous) {
            pp_insert_item(state, &action.previous);
        }
    }
    printf("OK UNDO %s %s\n", name, action.id);
}
