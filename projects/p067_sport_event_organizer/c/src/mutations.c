#include "app.h"

const char *mut_add(Store *state, int event_id, const char *sport, int date,
                    const char *location, int capacity) {
    if (store_get(state, event_id) != NULL) {
        return "DUP";
    }
    if (!store_add(state, event_id, sport, date, location, capacity)) {
        return "CAPACITY";
    }
    return "";
}

const char *mut_register(Store *state, int event_id, int team_id, int players) {
    Event *event = store_get(state, event_id);
    if (event == NULL) {
        return "NOT_FOUND";
    }
    if (event->played) {
        return "STATE";
    }
    if (store_team_index(event, team_id) >= 0) {
        return "DUP";
    }
    if (event->team_count >= MAX_TEAMS) {
        return "CAPACITY";
    }
    if (event->total_players + players > event->capacity) {
        return "CAPACITY";
    }
    store_add_team(event, team_id, players);
    return "";
}

const char *mut_assign(Store *state, int event_id, const char *referee) {
    Event *event = store_get(state, event_id);
    if (event == NULL) {
        return "NOT_FOUND";
    }
    if (event->played) {
        return "STATE";
    }
    if (event->referee[0] != '\0') {
        return "CONFLICT";
    }
    snprintf(event->referee, FIELD_SIZE, "%s", referee);
    return "";
}

const char *mut_result(Store *state, int event_id, int home_score, int away_score) {
    Event *event = store_get(state, event_id);
    if (event == NULL) {
        return "NOT_FOUND";
    }
    if (event->played) {
        return "STATE";
    }
    if (event->team_count < 2 || event->referee[0] == '\0') {
        return "STATE";
    }
    event->played = 1;
    event->home_score = home_score;
    event->away_score = away_score;
    return "";
}

const char *mut_remove(Store *state, int event_id, Event *snapshot) {
    Event *event = store_get(state, event_id);
    if (event == NULL) {
        return "NOT_FOUND";
    }
    *snapshot = *event;
    store_remove(state, event_id);
    return "";
}
