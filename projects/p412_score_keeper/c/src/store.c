#include "app.h"

static void set_name(char *dst, const char *src) {
    int index = 0;
    while (src[index] != '\0' && index < NAME_CAP - 1) {
        dst[index] = src[index];
        index += 1;
    }
    dst[index] = '\0';
}

void state_new(State *state) {
    memset(state, 0, sizeof(State));
    state->active = false;
    state->period = 0;
    state->seq = 0;
    state->tick = 0;
    state->undone = 0;
    state->event_count = 0;
    state->home[0] = '\0';
    state->away[0] = '\0';
}

void state_activate(State *state, const char *home, const char *away, int period) {
    state_new(state);
    state->active = true;
    set_name(state->home, home);
    set_name(state->away, away);
    state->period = period;
}

const char *team_name(const State *state, int side) {
    if (side == SIDE_HOME) {
        return state->home;
    }
    return state->away;
}

int side_for_name(const State *state, const char *name) {
    char folded[NAME_CAP];
    char current[NAME_CAP];
    if (!state->active) {
        return -1;
    }
    upper_copy(folded, name, NAME_CAP);
    upper_copy(current, state->home, NAME_CAP);
    if (strcmp(folded, current) == 0) {
        return SIDE_HOME;
    }
    upper_copy(current, state->away, NAME_CAP);
    if (strcmp(folded, current) == 0) {
        return SIDE_AWAY;
    }
    return -1;
}

void rename_team(State *state, int side, const char *name) {
    if (side == SIDE_HOME) {
        set_name(state->home, name);
    } else {
        set_name(state->away, name);
    }
}

Event append_event(State *state, int side, int points, int tick) {
    Event event;
    event.seq = state->seq + 1;
    event.side = side;
    event.points = points;
    event.tick = tick;
    state->seq = event.seq;
    if (state->event_count < MAX_EVENTS) {
        state->events[state->event_count] = event;
        state->event_count += 1;
    }
    state->tick = tick;
    return event;
}

int undo_events(State *state, int count) {
    int removed = 0;
    while (removed < count && state->event_count > 0) {
        state->event_count -= 1;
        removed += 1;
    }
    state->undone += removed;
    if (state->event_count > 0) {
        state->tick = state->events[state->event_count - 1].tick;
    } else {
        state->tick = 0;
    }
    return removed;
}

int team_score(const State *state, int side) {
    int total = 0;
    int index = 0;
    while (index < state->event_count) {
        if (state->events[index].side == side) {
            total += state->events[index].points;
        }
        index += 1;
    }
    return total;
}

int team_events(const State *state, int side) {
    int count = 0;
    int index = 0;
    while (index < state->event_count) {
        if (state->events[index].side == side) {
            count += 1;
        }
        index += 1;
    }
    return count;
}

const Event *last_event(const State *state) {
    if (state->event_count == 0) {
        return NULL;
    }
    return &state->events[state->event_count - 1];
}

int total_points(const State *state) {
    int total = 0;
    int index = 0;
    while (index < state->event_count) {
        total += state->events[index].points;
        index += 1;
    }
    return total;
}
