#include "app.h"

#include <stdbool.h>
#include <string.h>

void reset_state(RaceState *state, int track_len, int energy) {
    state->initialized = true;
    state->track_len = track_len;
    state->base_energy = energy;
    state->tick = 0;
    state->total_steps = 0;
    state->vehicle_count = 0;
    state->hazard_count = 0;
    state->undo_count = 0;
}

Vehicle *find_vehicle(RaceState *state, const char *vid) {
    for (int i = 0; i < state->vehicle_count; ++i) {
        if (strcmp(state->vehicles[i].id, vid) == 0) {
            return &state->vehicles[i];
        }
    }
    return NULL;
}

const Vehicle *find_vehicle_const(const RaceState *state, const char *vid) {
    for (int i = 0; i < state->vehicle_count; ++i) {
        if (strcmp(state->vehicles[i].id, vid) == 0) {
            return &state->vehicles[i];
        }
    }
    return NULL;
}

int add_vehicle(RaceState *state, const char *vid, int accel, int handling, int mass) {
    if (state->vehicle_count >= MAX_VEHICLES) {
        return 2;
    }
    if (find_vehicle(state, vid) != NULL) {
        return 1;
    }
    Vehicle *veh = &state->vehicles[state->vehicle_count];
    snprintf(veh->id, sizeof(veh->id), "%s", vid);
    veh->accel = accel;
    veh->handling = handling;
    veh->mass = mass;
    veh->pos = 0;
    veh->speed = 0;
    veh->energy = state->base_energy;
    veh->spins = 0;
    veh->finish_tick = 0;
    snprintf(veh->status, sizeof(veh->status), "READY");
    state->vehicle_count += 1;
    return 0;
}

int hazard_level(const RaceState *state, int sector) {
    for (int i = 0; i < state->hazard_count; ++i) {
        if (state->hazard_sector[i] == sector) {
            return state->hazard_level[i];
        }
    }
    return 0;
}

void set_hazard(RaceState *state, int sector, int level) {
    for (int i = 0; i < state->hazard_count; ++i) {
        if (state->hazard_sector[i] == sector) {
            if (level > state->hazard_level[i]) {
                state->hazard_level[i] = level;
            }
            return;
        }
    }
    if (state->hazard_count < MAX_HAZARDS) {
        state->hazard_sector[state->hazard_count] = sector;
        state->hazard_level[state->hazard_count] = level;
        state->hazard_count += 1;
    }
}

void capture(RaceState *state, const char *label) {
    Snapshot *snap;
    if (state->undo_count >= UNDO_LIMIT) {
        for (int i = 1; i < UNDO_LIMIT; ++i) {
            state->undo[i - 1] = state->undo[i];
        }
        state->undo_count = UNDO_LIMIT - 1;
    }
    snap = &state->undo[state->undo_count];
    snprintf(snap->label, sizeof(snap->label), "%s", label);
    snap->track_len = state->track_len;
    snap->base_energy = state->base_energy;
    snap->tick = state->tick;
    snap->total_steps = state->total_steps;
    snap->vehicle_count = state->vehicle_count;
    for (int i = 0; i < state->vehicle_count; ++i) {
        snap->vehicles[i] = state->vehicles[i];
    }
    snap->hazard_count = state->hazard_count;
    for (int i = 0; i < state->hazard_count; ++i) {
        snap->hazard_sector[i] = state->hazard_sector[i];
        snap->hazard_level[i] = state->hazard_level[i];
    }
    state->undo_count += 1;
}

const char *restore(RaceState *state) {
    if (state->undo_count <= 0) {
        return NULL;
    }
    state->undo_count -= 1;
    Snapshot *snap = &state->undo[state->undo_count];
    state->track_len = snap->track_len;
    state->base_energy = snap->base_energy;
    state->tick = snap->tick;
    state->total_steps = snap->total_steps;
    state->vehicle_count = snap->vehicle_count;
    for (int i = 0; i < snap->vehicle_count; ++i) {
        state->vehicles[i] = snap->vehicles[i];
    }
    state->hazard_count = snap->hazard_count;
    for (int i = 0; i < snap->hazard_count; ++i) {
        state->hazard_sector[i] = snap->hazard_sector[i];
        state->hazard_level[i] = snap->hazard_level[i];
    }
    return snap->label;
}

int sorted_ids(const RaceState *state, int ids[MAX_VEHICLES]) {
    int count = state->vehicle_count;
    for (int i = 0; i < count; ++i) {
        ids[i] = i;
    }
    for (int i = 1; i < count; ++i) {
        int key = ids[i];
        int j = i - 1;
        while (j >= 0 && strcmp(state->vehicles[ids[j]].id, state->vehicles[key].id) > 0) {
            ids[j + 1] = ids[j];
            j -= 1;
        }
        ids[j + 1] = key;
    }
    return count;
}

int vehicle_score(const Vehicle *veh, int track_len) {
    int value = veh->pos * 100 + veh->speed * 10 + veh->energy * 2 - veh->spins * 50;
    if (strcmp(veh->status, "FINISHED") == 0) {
        value += track_len * 50 + 5000 - veh->finish_tick * 10;
    }
    if (value < 0) {
        return 0;
    }
    return value;
}

int vehicle_count(const RaceState *state) {
    return state->vehicle_count;
}

int hazard_count(const RaceState *state) {
    return state->hazard_count;
}
