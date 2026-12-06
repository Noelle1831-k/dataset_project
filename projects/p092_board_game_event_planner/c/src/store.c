#include "app.h"

void init_state(State *state) {
    memset(state, 0, sizeof(State));
}

State *snapshot_state(const State *state) {
    State *copy = (State *)malloc(sizeof(State));
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, state, sizeof(State));
    return copy;
}

int find_event(const State *state, const char *eid) {
    int i = 0;
    while (i < state->event_count) {
        if (strcmp(state->events[i].id, eid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int find_player(const State *state, const char *pid) {
    int i = 0;
    while (i < state->player_count) {
        if (strcmp(state->players[i].id, pid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int find_game(const State *state, const char *gid) {
    int i = 0;
    while (i < state->game_count) {
        if (strcmp(state->games[i].id, gid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int find_session(const State *state, const char *eid) {
    int i = 0;
    while (i < state->session_count) {
        if (strcmp(state->sessions[i].eid, eid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int find_attendee(const State *state, const char *eid, const char *pid) {
    int i = 0;
    while (i < state->attendee_count) {
        if (strcmp(state->attendees[i].eid, eid) == 0 &&
            strcmp(state->attendees[i].pid, pid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

void add_attendee(State *state, const char *eid, const char *pid, int pref) {
    Attendee *row = &state->attendees[state->attendee_count];
    copy_text(row->eid, ID_CAP, eid);
    copy_text(row->pid, ID_CAP, pid);
    row->pref = pref;
    state->attendee_count += 1;
}

int remove_attendee(State *state, const char *eid, const char *pid) {
    int found = find_attendee(state, eid, pid);
    if (found < 0) {
        return 0;
    }
    int i = found;
    while (i + 1 < state->attendee_count) {
        state->attendees[i] = state->attendees[i + 1];
        i += 1;
    }
    state->attendee_count -= 1;
    return 1;
}

int party_size(const State *state, const char *eid) {
    int total = 0;
    int i = 0;
    while (i < state->attendee_count) {
        if (strcmp(state->attendees[i].eid, eid) == 0) {
            total += 1;
        }
        i += 1;
    }
    return total;
}
