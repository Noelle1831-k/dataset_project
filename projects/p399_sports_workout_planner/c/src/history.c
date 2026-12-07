#include "app.h"

void record_action(State *state, const char *kind, const char *ex_id,
                   const Exercise *snapshot) {
    if (state->history_count >= MAX_ACTIONS) {
        for (int index = 0; index + 1 < state->history_count; index += 1) {
            state->history[index] = state->history[index + 1];
        }
        state->history_count -= 1;
    }
    Action *action = &state->history[state->history_count];
    memset(action, 0, sizeof(*action));
    copy_text(action->kind, sizeof(action->kind), kind);
    copy_text(action->id, ID_MAX, ex_id);
    action->has_snap = snapshot != NULL;
    if (snapshot != NULL) {
        action->snap = *snapshot;
    }
    state->history_count += 1;
}

int undo_action(State *state, char *kind, char *ex_id) {
    if (state->history_count <= 0) {
        return 0;
    }
    state->history_count -= 1;
    Action action = state->history[state->history_count];
    copy_text(kind, 8, action.kind);
    copy_text(ex_id, ID_MAX, action.id);
    if (strcmp(action.kind, "ADD") == 0) {
        delete_exercise(state, action.id);
        return 1;
    }
    if (strcmp(action.kind, "REMOVE") == 0) {
        if (action.has_snap && state->count < MAX_EXERCISES) {
            state->exercises[state->count] = action.snap;
            state->count += 1;
        }
        return 1;
    }
    Exercise *target = lookup_exercise(state, action.id);
    if (target != NULL && action.has_snap) {
        restore_exercise(target, &action.snap);
    }
    return 1;
}
