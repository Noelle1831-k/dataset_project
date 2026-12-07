#include "common.h"

static int primary_value(const Car *car, const char *sort_key) {
    if (strcmp(sort_key, "best") == 0) {
        return car->best;
    }
    if (strcmp(sort_key, "races") == 0) {
        return car->races;
    }
    return car->points;
}

void srch_order(Car *cars, int count, const char *sort_key) {
    for (int i = 1; i < count; i++) {
        Car key = cars[i];
        int j = i - 1;
        int key_primary = primary_value(&key, sort_key);
        while (j >= 0) {
            int previous = primary_value(&cars[j], sort_key);
            bool ahead = key_primary > previous
                || (key_primary == previous && strcmp(key.car_id, cars[j].car_id) < 0);
            if (!ahead) {
                break;
            }
            cars[j + 1] = cars[j];
            j--;
        }
        cars[j + 1] = key;
    }
}

bool srch_filter(Registry *reg, const ParsedLine *line, char lines[][OUT_LINE],
                 int *line_count, Error *err) {
    const char *optional[] = {"min_points", "min_races", "status"};
    int64_t min_points = 0;
    int64_t min_races = 0;
    const char *status = "all";
    if (!lex_require(line, NULL, 0, optional, 3, err)) {
        return false;
    }
    if (lex_has(line, "min_points")
        && !lex_int(lex_get(line, "min_points"), 0, 100000, &min_points, err)) {
        return false;
    }
    if (lex_has(line, "min_races")
        && !lex_int(lex_get(line, "min_races"), 0, 100000, &min_races, err)) {
        return false;
    }
    if (lex_has(line, "status")) {
        status = lex_get(line, "status");
        if (strcmp(status, "all") != 0 && strcmp(status, "ready") != 0
            && strcmp(status, "retired") != 0) {
            lex_error(err, "ARG");
            return false;
        }
    }
    Car all[REG_MAX_CARS];
    Car selected[REG_MAX_CARS];
    int total = reg_list(reg, all);
    int matched = 0;
    for (int i = 0; i < total; i++) {
        Car *car = &all[i];
        if (car->points < min_points || car->races < min_races) {
            continue;
        }
        if (strcmp(status, "ready") == 0 && car->damage >= 100) {
            continue;
        }
        if (strcmp(status, "retired") == 0 && car->damage < 100) {
            continue;
        }
        selected[matched++] = *car;
    }
    snprintf(lines[0], OUT_LINE, "OK FILTER count=%d", matched);
    for (int i = 0; i < matched; i++) {
        Car *car = &selected[i];
        snprintf(lines[i + 1], OUT_LINE,
                 "CAR car=%s points=%d best=%d races=%d damage=%d tune=%d",
                 car->car_id, car->points, car->best, car->races, car->damage, car->tune);
    }
    *line_count = matched + 1;
    return true;
}

bool srch_leaderboard(Registry *reg, int top_k, const char *sort_key,
                      char lines[][OUT_LINE], int *line_count, Error *err) {
    Car cars[REG_MAX_CARS];
    int count = reg_list(reg, cars);
    if (count == 0) {
        lex_error(err, "EMPTY");
        return false;
    }
    srch_order(cars, count, sort_key);
    int shown = top_k < count ? top_k : count;
    snprintf(lines[0], OUT_LINE, "OK LEADERBOARD count=%d", shown);
    for (int i = 0; i < shown; i++) {
        Car *car = &cars[i];
        snprintf(lines[i + 1], OUT_LINE,
                 "RANK pos=%d car=%s points=%d best=%d races=%d",
                 i + 1, car->car_id, car->points, car->best, car->races);
    }
    *line_count = shown + 1;
    return true;
}
