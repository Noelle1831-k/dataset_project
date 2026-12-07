#include "app.hpp"

void push_action(State *state, const Action *action) {
    if (state->action_count >= MAX_ACTIONS) {
        for (int i = 0; i + 1 < state->action_count; i += 1) {
            state->actions[i] = state->actions[i + 1];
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
    if (event == nullptr) {
        return false;
    }
    if (kind == ACT_INVITE) {
        return remove_guest(event, action->guest);
    }
    if (kind == ACT_RSVP) {
        Guest *guest = find_guest(event, action->guest);
        if (guest == nullptr) {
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

std::string handle_undo(State *state, const std::string *parts, int count) {
    if (count != 2) {
        return "ERR ARITY";
    }
    long long wanted = 0;
    if (!parse_int(parts[1], 1, 50, &wanted)) {
        return "ERR BAD_COUNT";
    }
    int done = undo(state, static_cast<int>(wanted));
    char buffer[48];
    std::snprintf(buffer, sizeof(buffer), "OK UNDO %d", done);
    return std::string(buffer);
}
