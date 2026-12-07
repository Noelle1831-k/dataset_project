#include "common.h"

const char *const STATUS_RUNNING = "RUNNING";
const char *const STATUS_FINISHED = "FINISHED";
const char *const STATUS_TIMEOUT = "TIMEOUT";
const char *const STATUS_OUT_OF_FUEL = "OUT_OF_FUEL";
const char *const STATUS_WORN = "WORN";

static const char *const MODE_NAMES[] = {"eco", "normal", "push"};

void dom_car_init(Car *car, const char *cid, const char *name, int64_t speed,
                  int64_t grip, int64_t fuel) {
    memset(car, 0, sizeof(Car));
    snprintf(car->cid, ID_LEN, "%s", cid);
    snprintf(car->name, NAME_LEN, "%s", name);
    car->speed = speed;
    car->grip = grip;
    car->cap = fuel;
    car->fuel = fuel;
    car->status[0] = '\0';
    snprintf(car->status, STATUS_LEN, "%s", STATUS_RUNNING);
}

bool dom_car_active(const Car *car) {
    return strcmp(car->status, STATUS_RUNNING) == 0;
}

Snapshot dom_snapshot(const Car *car) {
    Snapshot snap;
    memset(&snap, 0, sizeof(Snapshot));
    snprintf(snap.cid, ID_LEN, "%s", car->cid);
    snprintf(snap.status, STATUS_LEN, "%s", car->status);
    snap.dist = car->dist;
    snap.ticks = car->ticks;
    snap.fuel = car->fuel;
    snap.wear = car->wear;
    snap.bonus = car->bonus;
    snap.moves = car->moves;
    return snap;
}

void dom_restore(Car *car, const Snapshot *snap) {
    car->dist = snap->dist;
    car->ticks = snap->ticks;
    car->fuel = snap->fuel;
    car->wear = snap->wear;
    car->bonus = snap->bonus;
    car->moves = snap->moves;
    snprintf(car->status, STATUS_LEN, "%s", snap->status);
}

void dom_session_init(Session *session, const char *track, int64_t laps, int64_t limit) {
    memset(session, 0, sizeof(Session));
    snprintf(session->track, TRACK_LEN, "%s", track);
    session->laps = laps;
    session->limit = limit;
    session->active = true;
}

int64_t dom_target_distance(const Session *session) {
    return session->laps * 1000;
}

ModeRule dom_mode(const char *mode) {
    ModeRule rule;
    if (strcmp(mode, "eco") == 0) {
        rule.mult = 60;
        rule.fuel_num = 2;
        rule.wear_div = 50;
        rule.bonus = 4;
        rule.lat = 0;
        return rule;
    }
    if (strcmp(mode, "push") == 0) {
        rule.mult = 130;
        rule.fuel_num = 5;
        rule.wear_div = 10;
        rule.bonus = 15;
        rule.lat = 5;
        return rule;
    }
    rule.mult = 100;
    rule.fuel_num = 3;
    rule.wear_div = 25;
    rule.bonus = 8;
    rule.lat = 2;
    return rule;
}

const char *const *dom_mode_names(int *count) {
    *count = 3;
    return MODE_NAMES;
}

bool dom_valid_car(const Car *car) {
    if (car->speed < 10 || car->speed > 400) {
        return false;
    }
    if (car->grip < 0 || car->grip > 100) {
        return false;
    }
    if (car->fuel < 0 || car->fuel > car->cap) {
        return false;
    }
    if (car->wear < 0 || car->wear > 100) {
        return false;
    }
    return car->dist >= 0 && car->ticks >= 0 && car->bonus >= 0;
}
