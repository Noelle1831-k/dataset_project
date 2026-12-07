#include "app.h"

static void print_car(const Car *car) {
    printf("CAR %s %d %d %d %s %d\n", car->cid, car->hp, car->mass, car->grip,
           mode_name(car->mode), car->tuned);
}

static int compare_car_ids(const void *left, const void *right) {
    const Car *a = *(const Car **)left;
    const Car *b = *(const Car **)right;
    return strcmp(a->cid, b->cid);
}

static void query_cars(const State *state) {
    const Car *order[MAX_CARS];
    for (int i = 0; i < state->car_count; i += 1) {
        order[i] = &state->cars[i];
    }
    qsort(order, (size_t)state->car_count, sizeof(order[0]), compare_car_ids);
    printf("CARS %d\n", state->car_count);
    for (int i = 0; i < state->car_count; i += 1) {
        print_car(order[i]);
    }
}

static void query_car(const State *state, char *args[], int argc) {
    if (argc != 1) {
        print_err("ARGS");
        return;
    }
    const Car *car = state_peek_car(state, args[0]);
    if (car == NULL) {
        print_err("NO_CAR");
        return;
    }
    print_car(car);
}

static void query_races(const State *state, char *args[], int argc) {
    if (argc != 1) {
        print_err("ARGS");
        return;
    }
    const Car *car = state_peek_car(state, args[0]);
    if (car == NULL) {
        print_err("NO_CAR");
        return;
    }
    int count = races_for(state, car->cid);
    printf("RACES %d\n", count);
    for (int i = 0; i < state->race_count; i += 1) {
        const Race *race = &state->races[i];
        if (strcmp(race->cid, car->cid) != 0) {
            continue;
        }
        printf("RACE %d %s %d %d %lld\n", race->rid, track_name(race->track),
               race->ticks, race->laps, race->total);
    }
}

static void query_score(const State *state, char *args[], int argc) {
    if (argc != 1) {
        print_err("ARGS");
        return;
    }
    const Car *car = state_peek_car(state, args[0]);
    if (car == NULL) {
        print_err("NO_CAR");
        return;
    }
    const Race *race = analytics_best_race(state, car->cid);
    if (race == NULL) {
        print_err("NO_DATA");
        return;
    }
    long long score = analytics_score(race->total, car->mass);
    printf("SCORE %s %lld %lld\n", car->cid, score, race->total);
}

void query_command(const State *state, char *args[], int argc) {
    if (argc == 0) {
        print_err("SYNTAX");
        return;
    }
    if (text_is(args[0], "CARS")) {
        if (argc != 1) {
            print_err("ARGS");
            return;
        }
        query_cars(state);
        return;
    }
    if (text_is(args[0], "CAR")) {
        query_car(state, &args[1], argc - 1);
        return;
    }
    if (text_is(args[0], "RACES")) {
        query_races(state, &args[1], argc - 1);
        return;
    }
    if (text_is(args[0], "SCORE")) {
        query_score(state, &args[1], argc - 1);
        return;
    }
    print_err("SYNTAX");
}
