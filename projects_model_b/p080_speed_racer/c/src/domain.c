#include "common.h"

const char *const DOM_VEHICLES[3] = {"BOLT", "COMET", "TITAN"};
const int DOM_VEHICLE_BONUS[3][3] = {{8, 1, -2}, {2, 6, 1}, {-2, 1, 9}};
const char *const DOM_SETUPS[3] = {"BALANCED", "SLICK", "GRIP"};
const int DOM_SETUP_BONUS[3][3] = {{0, 0, 0}, {4, 2, -2}, {-2, 0, 6}};
const char *const DOM_TRACKS[3] = {"STREET", "RING", "ALPINE"};
const int DOM_TRACK_WEIGHTS[3][4] = {
    {2, 1, 1, 2400},
    {1, 1, 2, 3000},
    {1, 2, 3, 3600},
};
const char *const DOM_WEATHERS[3] = {"CLEAR", "RAIN", "FOG"};

static int find_name(const char *const names[], int count, const char *value) {
    for (int i = 0; i < count; i++) {
        if (strcmp(names[i], value) == 0) return i;
    }
    return -1;
}

void dom_effective(const Racer *racer, int effective[3]) {
    int vehicle = find_name(DOM_VEHICLES, 3, racer->vehicle);
    int setup = find_name(DOM_SETUPS, 3, racer->setup);
    if (vehicle < 0) vehicle = 0;
    if (setup < 0) setup = 0;
    int values[3] = {
        racer->speed + DOM_VEHICLE_BONUS[vehicle][0] + DOM_SETUP_BONUS[setup][0],
        racer->accel + DOM_VEHICLE_BONUS[vehicle][1] + DOM_SETUP_BONUS[setup][1],
        racer->handling + DOM_VEHICLE_BONUS[vehicle][2] + DOM_SETUP_BONUS[setup][2]
    };
    for (int i = 0; i < 3; i++) {
        if (values[i] < 0) values[i] = 0;
        if (values[i] > 120) values[i] = 120;
        effective[i] = values[i];
    }
}

bool dom_build_racer(const char *id, const char *vehicle, int speed, int accel,
                     int handling, Racer *racer) {
    if (id == NULL || strlen(id) > 15) return false;
    if (find_name(DOM_VEHICLES, 3, vehicle) < 0) return false;
    if (speed < 1 || speed > 100 || accel < 1 || accel > 100 ||
        handling < 1 || handling > 100) return false;
    memset(racer, 0, sizeof(*racer));
    strncpy(racer->id, id, sizeof(racer->id) - 1);
    strncpy(racer->vehicle, vehicle, sizeof(racer->vehicle) - 1);
    strncpy(racer->setup, "BALANCED", sizeof(racer->setup) - 1);
    racer->speed = speed;
    racer->accel = accel;
    racer->handling = handling;
    racer->points = 0;
    racer->races = 0;
    racer->best_ms = 0;
    return true;
}
