#include "app.h"

void store_reset(Store *state) {
    state->event_count = 0;
}

int store_find_index(const Store *state, int event_id) {
    for (int index = 0; index < state->event_count; index++) {
        if (state->events[index].id == event_id) {
            return index;
        }
    }
    return -1;
}

Event *store_get(Store *state, int event_id) {
    int index = store_find_index(state, event_id);
    if (index < 0) {
        return NULL;
    }
    return &state->events[index];
}

int store_add(Store *state, int event_id, const char *sport, int date,
              const char *location, int capacity) {
    if (state->event_count >= MAX_EVENTS) {
        return 0;
    }
    Event *event = &state->events[state->event_count];
    memset(event, 0, sizeof(Event));
    event->id = event_id;
    snprintf(event->sport, FIELD_SIZE, "%s", sport);
    event->date = date;
    snprintf(event->location, FIELD_SIZE, "%s", location);
    event->capacity = capacity;
    state->event_count++;
    return 1;
}

int store_remove(Store *state, int event_id) {
    int index = store_find_index(state, event_id);
    if (index < 0) {
        return 0;
    }
    for (int position = index; position < state->event_count - 1; position++) {
        state->events[position] = state->events[position + 1];
    }
    state->event_count--;
    return 1;
}

int store_restore(Store *state, const Event *snapshot) {
    if (state->event_count >= MAX_EVENTS) {
        return 0;
    }
    state->events[state->event_count] = *snapshot;
    state->event_count++;
    return 1;
}

int store_team_index(const Event *event, int team_id) {
    for (int index = 0; index < event->team_count; index++) {
        if (event->team_ids[index] == team_id) {
            return index;
        }
    }
    return -1;
}

int store_add_team(Event *event, int team_id, int players) {
    if (event->team_count >= MAX_TEAMS) {
        return 0;
    }
    event->team_ids[event->team_count] = team_id;
    event->team_count++;
    event->total_players += players;
    return 1;
}

int store_remove_team(Event *event, int team_id, int players) {
    int index = store_team_index(event, team_id);
    if (index < 0) {
        return 0;
    }
    for (int position = index; position < event->team_count - 1; position++) {
        event->team_ids[position] = event->team_ids[position + 1];
    }
    event->team_count--;
    event->total_players -= players;
    return 1;
}
