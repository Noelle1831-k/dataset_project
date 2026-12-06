#include "../src/app.h"

void car_init(Car *car, int cid, const char *name, int speed, int handling,
    int nitro, int fuel) {
    car->cid = cid;
    snprintf(car->name, sizeof(car->name), "%s", name);
    car->speed = speed;
    car->handling = handling;
    car->nitro = nitro;
    car->fuel = fuel;
    car->pos = 0;
    car->heat = 0;
    car->busted = 0;
    car->finished = 0;
    car->order = 0;
}

void car_copy(Car *dst, const Car *src) {
    *dst = *src;
    memcpy(dst->name, src->name, sizeof(dst->name));
}

const char *car_status(const Car *car) {
    if (car->busted) {
        return "BUSTED";
    }
    if (car->finished) {
        return "FINISHED";
    }
    return "RACING";
}

void race_reset(Race *race, int track_len, int fuel, int heat_limit) {
    race->initialized = 1;
    race->track_len = track_len;
    race->start_fuel = fuel;
    race->heat_limit = heat_limit;
    race->tick = 0;
    race->actions = 0;
    race->nitro_used = 0;
    race->finish_counter = 0;
    race->car_count = 0;
    memset(race->cars, 0, sizeof(race->cars));
}

void race_snapshot(const Race *race, Snapshot *snap) {
    int i = 0;
    snap->initialized = race->initialized;
    snap->track_len = race->track_len;
    snap->start_fuel = race->start_fuel;
    snap->heat_limit = race->heat_limit;
    snap->tick = race->tick;
    snap->actions = race->actions;
    snap->nitro_used = race->nitro_used;
    snap->finish_counter = race->finish_counter;
    snap->car_count = race->car_count;
    while (i < race->car_count) {
        car_copy(&snap->cars[i], &race->cars[i]);
        i += 1;
    }
}

void race_restore(Race *race, const Snapshot *snap) {
    int i = 0;
    race->initialized = snap->initialized;
    race->track_len = snap->track_len;
    race->start_fuel = snap->start_fuel;
    race->heat_limit = snap->heat_limit;
    race->tick = snap->tick;
    race->actions = snap->actions;
    race->nitro_used = snap->nitro_used;
    race->finish_counter = snap->finish_counter;
    race->car_count = snap->car_count;
    while (i < snap->car_count) {
        car_copy(&race->cars[i], &snap->cars[i]);
        i += 1;
    }
}

int race_find(const Race *race, int cid) {
    int i = 0;
    while (i < race->car_count) {
        if (race->cars[i].cid == cid) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int race_add(Race *race, const Car *car) {
    if (race->car_count >= MAX_CARS) {
        return 0;
    }
    car_copy(&race->cars[race->car_count], car);
    race->car_count += 1;
    return 1;
}

int race_full(const Race *race) {
    if (race->car_count >= MAX_CARS) {
        return 1;
    }
    return 0;
}
