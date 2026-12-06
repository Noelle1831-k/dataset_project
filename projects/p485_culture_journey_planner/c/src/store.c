#include "app.h"

void state_init(State *state) {
    state->site_count = 0;
    state->trip_count = 0;
    state->history_count = 0;
}

Site *find_site(State *state, const char *id) {
    int i;
    for (i = 0; i < state->site_count; i++) {
        if (strcmp(state->sites[i].id, id) == 0) {
            return &state->sites[i];
        }
    }
    return NULL;
}

Trip *find_trip(State *state, const char *id) {
    int i;
    for (i = 0; i < state->trip_count; i++) {
        if (strcmp(state->trips[i].id, id) == 0) {
            return &state->trips[i];
        }
    }
    return NULL;
}

void add_site(State *state, const Site *site) {
    if (state->site_count < MAX_SITES) {
        state->sites[state->site_count] = *site;
        state->site_count++;
    }
}

void add_trip(State *state, const Trip *trip) {
    if (state->trip_count < MAX_TRIPS) {
        state->trips[state->trip_count] = *trip;
        state->trip_count++;
    }
}

void drop_site(State *state, const char *id) {
    int i;
    for (i = 0; i < state->site_count; i++) {
        if (strcmp(state->sites[i].id, id) == 0) {
            int j;
            for (j = i; j + 1 < state->site_count; j++) {
                state->sites[j] = state->sites[j + 1];
            }
            state->site_count--;
            return;
        }
    }
}

void drop_trip(State *state, const char *id) {
    int i;
    for (i = 0; i < state->trip_count; i++) {
        if (strcmp(state->trips[i].id, id) == 0) {
            int j;
            for (j = i; j + 1 < state->trip_count; j++) {
                state->trips[j] = state->trips[j + 1];
            }
            state->trip_count--;
            return;
        }
    }
}

int find_visit(const Trip *trip, const char *site_id) {
    int i;
    for (i = 0; i < trip->visit_count; i++) {
        if (strcmp(trip->visits[i].site, site_id) == 0) {
            return i;
        }
    }
    return -1;
}

int visit_count(const Trip *trip) {
    return trip->visit_count;
}

int day_load(State *state, const Trip *trip, int day) {
    int i;
    int load = 0;
    for (i = 0; i < trip->visit_count; i++) {
        if (trip->visits[i].day == day) {
            Site *site = find_site(state, trip->visits[i].site);
            if (site != NULL) {
                load += site->duration;
            }
        }
    }
    return load;
}

int spent(State *state, const Trip *trip) {
    int i;
    int total = 0;
    for (i = 0; i < trip->visit_count; i++) {
        Site *site = find_site(state, trip->visits[i].site);
        if (site != NULL) {
            total += site->fee;
        }
    }
    return total;
}

void record(State *state, const HistoryEntry *entry) {
    if (state->history_count < HISTORY_LIMIT) {
        state->history[state->history_count] = *entry;
        state->history_count++;
    } else {
        int i;
        for (i = 0; i + 1 < HISTORY_LIMIT; i++) {
            state->history[i] = state->history[i + 1];
        }
        state->history[HISTORY_LIMIT - 1] = *entry;
    }
}

bool pop_record(State *state, HistoryEntry *out) {
    if (state->history_count == 0) {
        return false;
    }
    state->history_count--;
    *out = state->history[state->history_count];
    return true;
}
