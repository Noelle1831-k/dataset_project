#include "app.h"

void mutation_add_car(State *state, History *hist, char *args[], int argc) {
    if (argc != 5) {
        print_err("ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        print_err("DOMAIN");
        return;
    }
    int hp = 0;
    int mass = 0;
    int grip = 0;
    if (!parse_bounded(args[1], 0, 1200, &hp) ||
        !parse_bounded(args[2], 100, 3000, &mass) ||
        !parse_bounded(args[3], 0, 10000, &grip)) {
        print_err("DOMAIN");
        return;
    }
    int mode = mode_index(args[4]);
    if (mode < 0) {
        print_err("DOMAIN");
        return;
    }
    if (state_find_car(state, args[0]) != NULL) {
        print_err("DUP_CAR");
        return;
    }
    if (state->car_count >= MAX_CARS) {
        print_err("DOMAIN");
        return;
    }
    history_push(hist, state);
    Car *slot = &state->cars[state->car_count];
    snprintf(slot->cid, ID_LEN, "%s", args[0]);
    slot->hp = hp;
    slot->mass = mass;
    slot->grip = grip;
    slot->mode = mode;
    slot->tuned = 0;
    state->car_count += 1;
    printf("OK %s\n", args[0]);
}

void mutation_tune(State *state, History *hist, char *args[], int argc) {
    if (argc != 2) {
        print_err("ARGS");
        return;
    }
    Car *car = state_find_car(state, args[0]);
    if (car == NULL) {
        print_err("NO_CAR");
        return;
    }
    int amount = 0;
    if (!parse_bounded(args[1], 1, 50, &amount)) {
        print_err("DOMAIN");
        return;
    }
    history_push(hist, state);
    car->tuned += amount;
    if (car->tuned > 100) {
        car->tuned = 100;
    }
    printf("OK %s %d\n", car->cid, car->tuned);
}

void mutation_race(State *state, History *hist, char *args[], int argc) {
    if (argc != 5) {
        print_err("ARGS");
        return;
    }
    int rid = 0;
    if (!parse_bounded(args[0], 1, 1000000000, &rid)) {
        print_err("DOMAIN");
        return;
    }
    if (rid <= max_rid(state)) {
        print_err("DUP_RACE");
        return;
    }
    const Car *car = state_peek_car(state, args[1]);
    if (car == NULL) {
        print_err("NO_CAR");
        return;
    }
    int track = track_index(args[2]);
    if (track < 0) {
        print_err("BAD_TRACK");
        return;
    }
    int ticks = 0;
    int laps = 0;
    if (!parse_bounded(args[3], 1, 600, &ticks) ||
        !parse_bounded(args[4], 1, 9, &laps)) {
        print_err("DOMAIN");
        return;
    }
    if (state->race_count >= MAX_RACES) {
        print_err("DOMAIN");
        return;
    }
    int weather = analytics_weather_for(state, track);
    long long total = analytics_simulate(car->hp, car->mass, car->grip, car->mode,
                                         car->tuned, track, ticks, laps, weather);
    history_push(hist, state);
    Race *slot = &state->races[state->race_count];
    slot->rid = rid;
    snprintf(slot->cid, ID_LEN, "%s", car->cid);
    slot->track = track;
    slot->ticks = ticks;
    slot->laps = laps;
    slot->total = total;
    state->race_count += 1;
    printf("OK %d %lld\n", rid, total);
}

void mutation_weather(State *state, History *hist, char *args[], int argc) {
    if (argc == 1) {
        int code = weather_index(args[0]);
        if (code < 0) {
            print_err("DOMAIN");
            return;
        }
        history_push(hist, state);
        state->weather = code;
        printf("OK %s\n", weather_name(code));
        return;
    }
    if (argc == 2) {
        int track = track_index(args[0]);
        if (track < 0) {
            print_err("BAD_TRACK");
            return;
        }
        int code = weather_index(args[1]);
        if (code < 0) {
            print_err("DOMAIN");
            return;
        }
        history_push(hist, state);
        state->overrides[track] = code;
        printf("OK %s\n", weather_name(code));
        return;
    }
    print_err("ARGS");
}
