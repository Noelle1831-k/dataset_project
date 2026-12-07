#include "app.h"

/* Fixed track/vehicle catalogs and garage lookup helpers. */

static const TrackRow TRACK_ROWS[4] = {
    {"city", 900, 120},
    {"desert", 1120, 260},
    {"alpine", 1300, 200},
    {"coast", 1010, 150},
};

static const VehicleRow VEHICLE_ROWS[4] = {
    {"bolt", 20, 90, 40},
    {"comet", -30, 130, 60},
    {"titan", 70, 80, 30},
    {"viper", -60, 160, 70},
};

void store_init(Garage *garage) {
    memset(garage, 0, sizeof(Garage));
    garage->state.track[0] = '\0';
    garage->state.laps = 0;
    garage->state.count = 0;
    garage->history.depth = 0;
}

bool store_track(const char *name, TrackRow *out) {
    for (int i = 0; i < 4; i += 1) {
        if (strcmp(TRACK_ROWS[i].id, name) == 0) {
            *out = TRACK_ROWS[i];
            return true;
        }
    }
    return false;
}

bool store_vehicle(const char *name, VehicleRow *out) {
    for (int i = 0; i < 4; i += 1) {
        if (strcmp(VEHICLE_ROWS[i].id, name) == 0) {
            *out = VEHICLE_ROWS[i];
            return true;
        }
    }
    return false;
}

Driver store_new_driver(const char *id, const char *vehicle, int skill,
                        int consistency) {
    Driver drv;
    memset(&drv, 0, sizeof(drv));
    snprintf(drv.id, sizeof(drv.id), "%s", id);
    snprintf(drv.vehicle, sizeof(drv.vehicle), "%s", vehicle);
    drv.skill = skill;
    drv.consistency = consistency;
    drv.boost = 0;
    drv.runs = 0;
    drv.best_total = NO_TIME;
    drv.best_lap = NO_TIME;
    drv.clean_laps = 0;
    return drv;
}

int store_find(const Garage *garage, const char *id) {
    for (int i = 0; i < garage->state.count; i += 1) {
        if (strcmp(garage->state.drivers[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

bool store_add(Garage *garage, const Driver *drv) {
    if (garage->state.count >= MAX_DRIVERS) {
        return false;
    }
    garage->state.drivers[garage->state.count] = *drv;
    garage->state.count += 1;
    return true;
}

bool store_remove(Garage *garage, const char *id) {
    int idx = store_find(garage, id);
    if (idx < 0) {
        return false;
    }
    for (int i = idx + 1; i < garage->state.count; i += 1) {
        garage->state.drivers[i - 1] = garage->state.drivers[i];
    }
    garage->state.count -= 1;
    return true;
}
