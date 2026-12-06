#include "../src/app.h"

const char *handle_init(Race *race, char **parts, int count) {
    if (count != 4) {
        return "ERR ARG";
    }
    int track = 0;
    int fuel = 0;
    int limit = 0;
    if (!parse_int(parts[1], 1, 100000, &track)) {
        return "ERR ARG";
    }
    if (!parse_int(parts[2], 0, 100000, &fuel)) {
        return "ERR ARG";
    }
    if (!parse_int(parts[3], 1, 100000, &limit)) {
        return "ERR ARG";
    }
    race_reset(race, track, fuel, limit);
    printf("OK INIT %d %d %d\n", track, fuel, limit);
    return NULL;
}

const char *handle_add(Race *race, char **parts, int count) {
    if (!race->initialized) {
        return "ERR STATE";
    }
    if (count != 6) {
        return "ERR ARG";
    }
    int cid = 0;
    int speed = 0;
    int handling = 0;
    int nitro = 0;
    if (!parse_int(parts[1], 1, 100000, &cid)) {
        return "ERR ARG";
    }
    if (!parse_name(parts[2])) {
        return "ERR ARG";
    }
    if (!parse_int(parts[3], 1, 100, &speed)) {
        return "ERR ARG";
    }
    if (!parse_int(parts[4], 1, 100, &handling)) {
        return "ERR ARG";
    }
    if (!parse_int(parts[5], 0, 10, &nitro)) {
        return "ERR ARG";
    }
    if (race_find(race, cid) >= 0) {
        return "ERR DUPLICATE";
    }
    if (race_full(race)) {
        return "ERR LIMIT";
    }
    Car car;
    car_init(&car, cid, parts[2], speed, handling, nitro, race->start_fuel);
    race_add(race, &car);
    race->actions += 1;
    printf("OK ADD %d\n", cid);
    return NULL;
}

const char *handle_move(Race *race, char **parts, int count) {
    if (!race->initialized) {
        return "ERR STATE";
    }
    if (count != 4) {
        return "ERR ARG";
    }
    int cid = 0;
    int delta = 0;
    int boost = 0;
    if (!parse_int(parts[1], 1, 100000, &cid)) {
        return "ERR ARG";
    }
    if (!parse_int(parts[2], 1, 50, &delta)) {
        return "ERR ARG";
    }
    if (!parse_flag(parts[3], &boost)) {
        return "ERR ARG";
    }
    int idx = race_find(race, cid);
    if (idx < 0) {
        return "ERR NOTFOUND";
    }
    Car *car = &race->cars[idx];
    if (car->busted) {
        return "ERR BUSTED";
    }
    if (car->finished) {
        return "ERR FINISHED";
    }
    if (boost > car->nitro) {
        return "ERR NITRO";
    }
    int step = delta;
    if (boost == 1) {
        step = (delta * 3) / 2;
    }
    int cost = step;
    if (car->fuel < cost) {
        return "ERR FUEL";
    }
    car->fuel -= cost;
    car->nitro -= boost;
    race->nitro_used += boost;
    car->pos += step;
    car->heat += delta / 2;
    if (boost == 1) {
        car->heat += 7;
    }
    race->tick += 1;
    race->actions += 1;
    printf("OK MOVE %d %d %d %d\n", cid, car->pos, car->heat, car->fuel);
    if (car->pos >= race->track_len) {
        car->pos = race->track_len;
        if (!car->finished) {
            car->finished = 1;
            race->finish_counter += 1;
            car->order = race->finish_counter;
            printf("FINISH %d %d\n", cid, car->order);
        }
    }
    if (car->heat > race->heat_limit) {
        if (!car->busted) {
            car->busted = 1;
            printf("BUSTED %d\n", cid);
        }
    }
    return NULL;
}
