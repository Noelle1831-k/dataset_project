#include "app.h"

void push_action(State *state, const Action *action) {
    if (state->action_count >= MAX_ACTIONS) {
        int tail = state->action_count - 1;
        if (tail > 0) {
            memmove(&state->actions[0], &state->actions[1],
                    (size_t)tail * sizeof(Action));
        }
        state->action_count -= 1;
    }
    state->actions[state->action_count] = *action;
    state->action_count += 1;
}

bool apply_inverse(State *state, const Action *action) {
    int kind = action->kind;
    Event *event = find_event(state, action->eid);
    if (kind == ACT_EVENT) {
        return remove_event(state, action->eid);
    }
    if (event == NULL) {
        return false;
    }
    if (kind == ACT_INVITE) {
        return remove_guest(event, action->guest);
    }
    if (kind == ACT_RSVP) {
        Guest *guest = find_guest(event, action->guest);
        if (guest == NULL) {
            return false;
        }
        guest->status = action->prev_status;
        guest->party = action->prev_party;
        guest->ts = action->prev_ts;
        return true;
    }
    return false;
}

int undo(State *state, int count) {
    int done = 0;
    while (done < count && state->action_count > 0) {
        state->action_count -= 1;
        Action action = state->actions[state->action_count];
        apply_inverse(state, &action);
        done += 1;
    }
    return done;
}

void handle_undo(State *state, char **parts, int count) {
    if (count != 2) {
        printf("ERR ARITY\n");
        return;
    }
    long long wanted = 0;
    if (!parse_int(parts[1], 1, 50, &wanted)) {
        printf("ERR BAD_COUNT\n");
        return;
    }
    int done = undo(state, (int)wanted);
    printf("OK UNDO %d\n", done);
}
