#include "app.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void apply_add(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out) {
    if (!arity_ok(count, 4)) {
        push_line(out, "ERR ARGS");
        return;
    }
    char vid[24];
    if (!parse_id(tokens[0], vid)) {
        push_line(out, "ERR ID");
        return;
    }
    const char *err = NULL;
    int accel = 0;
    int handling = 0;
    int mass = 0;
    if (read_bounded(tokens[1], 1, 100, &accel, &err) != 0) {
        push_line(out, err);
        return;
    }
    if (read_bounded(tokens[2], 1, 100, &handling, &err) != 0) {
        push_line(out, err);
        return;
    }
    if (read_bounded(tokens[3], 1, 100, &mass, &err) != 0) {
        push_line(out, err);
        return;
    }
    int outcome = add_vehicle(state, vid, accel, handling, mass);
    if (outcome == 1) {
        push_line(out, "ERR DUP");
        return;
    }
    if (outcome == 2) {
        push_line(out, "ERR RANGE");
        return;
    }
    Vehicle *veh = find_vehicle(state, vid);
    char buf[LINE_MAX_LEN];
    snprintf(buf, sizeof(buf), "OK ADD %s %d", vid, veh->energy);
    push_line(out, buf);
}

void apply_hazard(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out) {
    if (!arity_ok(count, 2)) {
        push_line(out, "ERR ARGS");
        return;
    }
    int sector = 0;
    int level = 0;
    if (!parse_int(tokens[0], &sector)) {
        push_line(out, "ERR ARGS");
        return;
    }
    if (sector < 0 || sector > state->track_len) {
        push_line(out, "ERR SECTOR");
        return;
    }
    if (!parse_int(tokens[1], &level)) {
        push_line(out, "ERR ARGS");
        return;
    }
    if (level < 1 || level > 100) {
        push_line(out, "ERR RANGE");
        return;
    }
    if (state->hazard_count >= MAX_HAZARDS && hazard_level(state, sector) == 0) {
        push_line(out, "ERR RANGE");
        return;
    }
    set_hazard(state, sector, level);
    int stored = hazard_level(state, sector);
    char buf[LINE_MAX_LEN];
    snprintf(buf, sizeof(buf), "OK HAZARD %d %d %d", sector, stored, state->hazard_count);
    push_line(out, buf);
}

void apply_step(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out) {
    if (!arity_ok(count, 4)) {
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
    if (strcmp(veh->status, "FINISHED") == 0) {
        push_line(out, "ERR FINISHED");
        return;
    }
    const char *err = NULL;
    int throttle = 0;
    int steer = 0;
    int boost = 0;
    if (read_bounded(tokens[1], 0, 100, &throttle, &err) != 0) {
        push_line(out, err);
        return;
    }
    if (read_bounded(tokens[2], -100, 100, &steer, &err) != 0) {
        push_line(out, err);
        return;
    }
    if (read_bounded(tokens[3], 0, 1, &boost, &err) != 0) {
        push_line(out, err);
        return;
    }
    int eff = veh->accel + veh->handling / 4;
    int gain = (throttle * eff) / 100;
    int drag = veh->mass / 10 + veh->speed / 40;
    int nxt = veh->speed + gain - drag;
    if (nxt < 0) {
        nxt = 0;
    }
    int turn = steer < 0 ? -steer : steer;
    if (veh->handling < turn) {
        nxt -= turn / 25;
        if (nxt < 0) {
            nxt = 0;
        }
    }
    int cost = 1 + throttle / 25 + turn / 50;
    if (veh->energy < cost) {
        push_line(out, "ERR ENERGY");
        return;
    }
    veh->energy -= cost;
    if (boost == 1 && veh->energy >= 10) {
        nxt += veh->handling / 2 + 5;
        veh->energy -= 10;
    }
    if (nxt > SPEED_CAP) {
        nxt = SPEED_CAP;
    }
    veh->speed = nxt;
    veh->pos += 1 + nxt / 100;
    state->tick += 1;
    state->total_steps += 1;
    if (veh->pos >= state->track_len) {
        veh->pos = state->track_len;
        if (strcmp(veh->status, "FINISHED") != 0) {
            snprintf(veh->status, sizeof(veh->status), "FINISHED");
            veh->finish_tick = state->tick;
        }
    } else {
        snprintf(veh->status, sizeof(veh->status), "RUNNING");
    }
    int level = hazard_level(state, veh->pos);
    if (level > 0) {
        veh->energy -= level;
        if (veh->energy < 0) {
            veh->energy = 0;
        }
        veh->speed = (veh->speed * (100 - level)) / 100;
        veh->spins += 1;
    }
    char buf[LINE_MAX_LEN];
    snprintf(buf, sizeof(buf), "OK STEP %s %d %d %d %s", vid, veh->pos, veh->speed,
             veh->energy, veh->status);
    push_line(out, buf);
}

void apply_score(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out) {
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
    snprintf(buf, sizeof(buf), "SCORE %s %d", vid, vehicle_score(veh, state->track_len));
    push_line(out, buf);
}
