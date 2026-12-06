#include "app.h"

int cmd_query(State *state, const Tokens *tokens) {
    if (tokens->argc != 2) {
        printf("ERR BAD_ARGS\n");
        return 0;
    }
    const char *eid = tokens->argv[1];
    int ev = find_event(state, eid);
    if (ev < 0) {
        printf("ERR NO_EVENT\n");
        return 0;
    }
    int order[MAX_ATTENDEES];
    int count = 0;
    int i = 0;
    while (i < state->attendee_count) {
        if (strcmp(state->attendees[i].eid, eid) == 0) {
            order[count] = i;
            count += 1;
        }
        i += 1;
    }
    int pos = 1;
    while (pos < count) {
        int key = order[pos];
        int pid_a = state->players[find_player(state, state->attendees[key].pid)].tier;
        int slot = pos - 1;
        while (slot >= 0) {
            const Attendee *other = &state->attendees[order[slot]];
            int tier_b = state->players[find_player(state, other->pid)].tier;
            int before = 0;
            if (tier_b < pid_a) {
                before = 1;
            } else if (tier_b == pid_a &&
                       strcmp(other->pid, state->attendees[key].pid) > 0) {
                before = 1;
            }
            if (!before) {
                break;
            }
            order[slot + 1] = order[slot];
            slot -= 1;
        }
        order[slot + 1] = key;
        pos += 1;
    }
    printf("ROSTER %s count=%d cap=%d\n", eid, count, state->events[ev].capacity);
    i = 0;
    while (i < count) {
        const Attendee *row = &state->attendees[order[i]];
        int pi = find_player(state, row->pid);
        printf("P %s %s %d %d\n", state->players[pi].id, state->players[pi].name,
               state->players[pi].tier, row->pref);
        i += 1;
    }
    return 1;
}

void top_event(const State *state, const char **best_id, int *best_count) {
    *best_id = "-";
    *best_count = 0;
    int best = -1;
    int i = 0;
    while (i < state->event_count) {
        int count = party_size(state, state->events[i].id);
        int better = 0;
        if (count > best) {
            better = 1;
        } else if (count == best && best >= 0 &&
                   strcmp(state->events[i].id, *best_id) < 0) {
            better = 1;
        }
        if (better) {
            *best_id = state->events[i].id;
            *best_count = count;
            best = count;
        }
        i += 1;
    }
}
