#include "common.h"

Racer dom_build(const char *id, const char *craft, int64_t accel, int64_t handling) {
    Racer racer;
    memset(&racer, 0, sizeof(racer));
    strcpy(racer.id, id);
    strcpy(racer.craft, craft);
    racer.accel = accel;
    racer.handling = handling;
    racer.distance = 0;
    racer.energy = 1000;
    strcpy(racer.status, "READY");
    racer.runs = 0;
    racer.best_gain = 0;
    return racer;
}

int64_t dom_capacity(const Racer *racer) {
    int64_t accel_bonus = 45;
    int64_t handling_bonus = 0;
    if (strcmp(racer->craft, "VECTOR") == 0) {
        accel_bonus = 20;
        handling_bonus = 25;
    } else if (strcmp(racer->craft, "PHOTON") == 0) {
        accel_bonus = 35;
        handling_bonus = 10;
    } else {
        accel_bonus = 25;
        handling_bonus = 20;
    }
    return racer->accel * 25 + accel_bonus + racer->handling * 10 + handling_bonus;
}

int64_t dom_gain(const Racer *racer, int64_t throttle, int64_t steer) {
    int64_t absolute_steer = steer < 0 ? -steer : steer;
    int64_t raw = dom_capacity(racer) * throttle - absolute_steer * 12 * throttle;
    return raw < 25 ? 25 : raw;
}

int64_t dom_cost(const Racer *racer, int64_t throttle, int64_t steer) {
    int64_t absolute_steer = steer < 0 ? -steer : steer;
    int64_t raw = throttle * 30 + absolute_steer * 10 - racer->handling * 2;
    return raw < 5 ? 5 : raw;
}

const char *dom_status_for(int64_t distance, int64_t energy) {
    if (distance >= 12000) {
        return "FINISHED";
    }
    if (energy <= 250) {
        return "LOW";
    }
    return "ACTIVE";
}
