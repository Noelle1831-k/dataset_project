#include "app.h"

static const ClassSpec SCOUT_SPEC = {100, 12, 20, 1};
static const ClassSpec CRUISER_SPEC = {250, 30, 45, 2};
static const ClassSpec DREAD_SPEC = {600, 70, 90, 4};

const ClassSpec *class_spec(const char *cls) {
    if (cls == NULL) {
        return NULL;
    }
    if (strcmp(cls, "SCOUT") == 0) {
        return &SCOUT_SPEC;
    }
    if (strcmp(cls, "CRUISER") == 0) {
        return &CRUISER_SPEC;
    }
    if (strcmp(cls, "DREAD") == 0) {
        return &DREAD_SPEC;
    }
    return NULL;
}

void reset_armada(Armada *state, long long credits, long long fuel) {
    state->ready = true;
    state->credits = credits;
    state->fuel = fuel;
    state->destroyed = 0;
    state->count = 0;
    state->hist_depth = 0;
}

int find_index(const Armada *state, const char *sid) {
    for (int i = 0; i < state->count; i += 1) {
        if (strcmp(state->ships[i].sid, sid) == 0) {
            return i;
        }
    }
    return -1;
}

Ship *find_ship(Armada *state, const char *sid) {
    int index = find_index(state, sid);
    if (index < 0) {
        return NULL;
    }
    return &state->ships[index];
}

void add_ship(Armada *state, const Ship *ship) {
    if (state->count >= MAX_SHIPS) {
        return;
    }
    state->ships[state->count] = *ship;
    state->count += 1;
}

bool remove_ship(Armada *state, const char *sid) {
    int index = find_index(state, sid);
    if (index < 0) {
        return false;
    }
    for (int i = index; i + 1 < state->count; i += 1) {
        state->ships[i] = state->ships[i + 1];
    }
    state->count -= 1;
    return true;
}

static int compare_ship_id(const void *left, const void *right) {
    const Ship *a = (const Ship *)left;
    const Ship *b = (const Ship *)right;
    return strcmp(a->sid, b->sid);
}

int ordered_ships(const Armada *state, Ship *out) {
    for (int i = 0; i < state->count; i += 1) {
        out[i] = state->ships[i];
    }
    qsort(out, (size_t)state->count, sizeof(Ship), compare_ship_id);
    return state->count;
}

Snapshot *take_snapshot(const Armada *state) {
    Snapshot *snap = (Snapshot *)malloc(sizeof(Snapshot));
    if (snap == NULL) {
        return NULL;
    }
    snap->credits = state->credits;
    snap->fuel = state->fuel;
    snap->destroyed = state->destroyed;
    snap->count = state->count;
    for (int i = 0; i < state->count; i += 1) {
        snap->ships[i] = state->ships[i];
    }
    return snap;
}

void restore_snapshot(Armada *state, const Snapshot *snap) {
    state->credits = snap->credits;
    state->fuel = snap->fuel;
    state->destroyed = snap->destroyed;
    state->count = snap->count;
    state->ready = true;
    for (int i = 0; i < snap->count; i += 1) {
        state->ships[i] = snap->ships[i];
    }
}

void format_ship_line(const Ship *ship, char *out, size_t cap) {
    snprintf(out, cap, "SHIP %s %s power=%lld hull=%lld",
             ship->sid, ship->cls, ship->power, ship->hull);
}
