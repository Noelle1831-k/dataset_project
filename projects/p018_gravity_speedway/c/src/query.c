#include "app.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void apply_query(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out) {
    if (!arity_ok(count, 1)) {
        push_line(out, "ERR ARGS");
        return;
    }
    char vid[24];
    if (!parse_id(tokens[0], vid)) {
        push_line(out, "ERR ID");
        return;
    }
    Vehicle *veh = find_vehicle(state, vid);
    if (veh == NULL) {
        push_line(out, "ERR NOVEH");
        return;
    }
    char buf[LINE_MAX_LEN];
    snprintf(buf, sizeof(buf), "VEH %s %d %d %d %d %d %d %d %s %d", veh->id, veh->pos,
             veh->speed, veh->energy, veh->accel, veh->handling, veh->mass, veh->spins,
             veh->status, vehicle_score(veh, state->track_len));
    push_line(out, buf);
}

void list_rows(RaceState *state, Lines *out) {
    int ids[MAX_VEHICLES];
    int count = sorted_ids(state, ids);
    for (int i = 0; i < count; ++i) {
        Vehicle *veh = &state->vehicles[ids[i]];
        char buf[LINE_MAX_LEN];
        snprintf(buf, sizeof(buf), "ROW %s %d %d %s", veh->id, veh->pos, veh->speed,
                 veh->status);
        push_line(out, buf);
    }
}

void apply_list(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out) {
    (void)tokens;
    if (!arity_ok(count, 0)) {
        push_line(out, "ERR ARGS");
        return;
    }
    char buf[LINE_MAX_LEN];
    snprintf(buf, sizeof(buf), "LIST %d", vehicle_count(state));
    push_line(out, buf);
    list_rows(state, out);
}

void apply_track(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out) {
    (void)tokens;
    if (!arity_ok(count, 0)) {
        push_line(out, "ERR ARGS");
        return;
    }
    char buf[LINE_MAX_LEN];
    snprintf(buf, sizeof(buf), "TRACK %d %d %d %d %d", state->track_len, state->base_energy,
             hazard_count(state), vehicle_count(state), state->tick);
    push_line(out, buf);
}
