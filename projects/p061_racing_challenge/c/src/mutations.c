#include "app.h"

/* Validated setup, tuning, boost and lap-simulation transitions. */

void do_init(Garage *garage, const Tokens *tokens, Buffer *out) {
    int laps = 0;
    if (tokens->count != 3) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    if (!parse_track(tokens->items[1])) {
        buf_add(out, "ERR BAD_TRACK");
        return;
    }
    if (!parse_int(tokens->items[2], 1, 50, &laps)) {
        buf_add(out, "ERR BAD_LAPS");
        return;
    }
    snprintf(garage->state.track, sizeof(garage->state.track), "%s",
             tokens->items[1]);
    garage->state.laps = laps;
    garage->state.count = 0;
    garage->history.depth = 0;
    buf_addf(out, "OK INIT %s %d", garage->state.track, laps);
}

void do_add(Garage *garage, const Tokens *tokens, Buffer *out) {
    char did[24];
    char vehicle[8];
    int skill = 0;
    int consistency = 0;
    if (tokens->count != 5) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    if (garage->state.track[0] == '\0') {
        buf_add(out, "ERR NO_RACE");
        return;
    }
    if (!parse_id(tokens->items[1], 16, did, sizeof(did))) {
        buf_add(out, "ERR BAD_ID");
        return;
    }
    if (!parse_vehicle(tokens->items[2])) {
        buf_add(out, "ERR BAD_VEHICLE");
        return;
    }
    snprintf(vehicle, sizeof(vehicle), "%s", tokens->items[2]);
    if (!parse_int(tokens->items[3], 0, 100, &skill)) {
        buf_add(out, "ERR BAD_SKILL");
        return;
    }
    if (!parse_int(tokens->items[4], 0, 100, &consistency)) {
        buf_add(out, "ERR BAD_CONSISTENCY");
        return;
    }
    if (store_find(garage, did) >= 0) {
        buf_add(out, "ERR DUP_ID");
        return;
    }
    if (garage->state.count >= MAX_DRIVERS) {
        buf_add(out, "ERR CAPACITY");
        return;
    }
    history_push(garage);
    Driver drv = store_new_driver(did, vehicle, skill, consistency);
    store_add(garage, &drv);
    buf_addf(out, "OK ADD %s %s", did, vehicle);
}

void do_tune(Garage *garage, const Tokens *tokens, Buffer *out) {
    char did[24];
    int skill = 0;
    int consistency = 0;
    if (tokens->count != 4) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    if (!parse_id(tokens->items[1], 16, did, sizeof(did))) {
        buf_add(out, "ERR BAD_ID");
        return;
    }
    int idx = store_find(garage, did);
    if (idx < 0) {
        buf_add(out, "ERR NOT_FOUND");
        return;
    }
    if (!parse_int(tokens->items[2], 0, 100, &skill)) {
        buf_add(out, "ERR BAD_SKILL");
        return;
    }
    if (!parse_int(tokens->items[3], 0, 100, &consistency)) {
        buf_add(out, "ERR BAD_CONSISTENCY");
        return;
    }
    history_push(garage);
    garage->state.drivers[idx].skill = skill;
    garage->state.drivers[idx].consistency = consistency;
    buf_addf(out, "OK TUNE %s %d %d", did, skill, consistency);
}

void do_boost(Garage *garage, const Tokens *tokens, Buffer *out) {
    char did[24];
    int amount = 0;
    if (tokens->count != 3) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    if (!parse_id(tokens->items[1], 16, did, sizeof(did))) {
        buf_add(out, "ERR BAD_ID");
        return;
    }
    int idx = store_find(garage, did);
    if (idx < 0) {
        buf_add(out, "ERR NOT_FOUND");
        return;
    }
    if (!parse_int(tokens->items[2], 1, 100, &amount)) {
        buf_add(out, "ERR BAD_AMOUNT");
        return;
    }
    VehicleRow row;
    if (!store_vehicle(garage->state.drivers[idx].vehicle, &row)) {
        buf_add(out, "ERR BAD_VEHICLE");
        return;
    }
    history_push(garage);
    int total = garage->state.drivers[idx].boost + amount;
    if (total > row.capacity) {
        total = row.capacity;
    }
    garage->state.drivers[idx].boost = total;
    buf_addf(out, "OK BOOST %s %d", did, total);
}

SimResult simulate_laps(const TrackRow *track, const VehicleRow *row,
                        const Driver *drv, int laps) {
    int seed = 0;
    for (size_t i = 0; drv->id[i] != '\0'; i += 1) {
        seed = (seed * 31 + drv->id[i]) % 997;
    }
    SimResult result;
    result.energy = drv->boost;
    result.total = 0;
    result.best = NO_TIME;
    result.clean = 0;
    int lap = 1;
    while (lap <= laps) {
        int lap_ms = track->base_ms + row->pace + (100 - drv->skill) * 3;
        int drift = (lap * 37 + seed) % (101 - drv->consistency);
        lap_ms += drift * 2;
        int used = 0;
        if (result.energy >= 20 && lap % 2 == 1) {
            result.energy -= 20;
            used = 1;
            lap_ms -= row->power;
        }
        if (lap_ms < 60) {
            lap_ms = 60;
        }
        int hazard = (lap * 131 + seed * 7 + track->hazard_bp) % 1000;
        if (hazard < track->hazard_bp && used == 0) {
            lap_ms += 80 + track->hazard_bp / 4;
        } else {
            result.clean += 1;
        }
        result.total += lap_ms;
        if (result.best < 0 || lap_ms < result.best) {
            result.best = lap_ms;
        }
        lap += 1;
    }
    return result;
}

void do_run(Garage *garage, const Tokens *tokens, Buffer *out) {
    char did[24];
    if (tokens->count != 2) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    if (!parse_id(tokens->items[1], 16, did, sizeof(did))) {
        buf_add(out, "ERR BAD_ID");
        return;
    }
    if (garage->state.track[0] == '\0') {
        buf_add(out, "ERR NO_RACE");
        return;
    }
    int idx = store_find(garage, did);
    if (idx < 0) {
        buf_add(out, "ERR NOT_FOUND");
        return;
    }
    TrackRow track;
    VehicleRow row;
    if (!store_track(garage->state.track, &track)) {
        buf_add(out, "ERR BAD_TRACK");
        return;
    }
    if (!store_vehicle(garage->state.drivers[idx].vehicle, &row)) {
        buf_add(out, "ERR BAD_VEHICLE");
        return;
    }
    history_push(garage);
    Driver *drv = &garage->state.drivers[idx];
    SimResult sim = simulate_laps(&track, &row, drv, garage->state.laps);
    drv->boost = sim.energy;
    drv->runs += 1;
    drv->clean_laps += sim.clean;
    if (drv->best_total < 0 || sim.total < drv->best_total) {
        drv->best_total = sim.total;
    }
    if (drv->best_lap < 0 || sim.best < drv->best_lap) {
        drv->best_lap = sim.best;
    }
    buf_addf(out, "OK RUN %s %d %d %d", did, sim.total, sim.best, sim.clean);
}

void do_drop(Garage *garage, const Tokens *tokens, Buffer *out) {
    char did[24];
    if (tokens->count != 2) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    if (!parse_id(tokens->items[1], 16, did, sizeof(did))) {
        buf_add(out, "ERR BAD_ID");
        return;
    }
    if (store_find(garage, did) < 0) {
        buf_add(out, "ERR NOT_FOUND");
        return;
    }
    history_push(garage);
    store_remove(garage, did);
    buf_addf(out, "OK DROP %s", did);
}
