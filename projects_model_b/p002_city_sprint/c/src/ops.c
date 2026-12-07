#include "common.h"

bool ops_register(Registry *registry, Journal *journal, const char *id, CarKind car,
                  int pace, int grip, Racer *out, Err *err) {
    Racer racer;
    if (reg_find(registry, id) != NULL) {
        err_set(err, "DUPLICATE");
        return false;
    }
    if (!dom_make_racer(&racer, id, car, pace, grip)) {
        err_set(err, "BAD_ENTITY");
        return false;
    }
    if (!jrn_record(journal, registry, err)) return false;
    if (!reg_add(registry, &racer, err)) return false;
    *out = racer;
    return true;
}

bool ops_sprint(Registry *registry, Journal *journal, const char *id, int laps,
                int traffic, WeatherKind weather, SprintResult *out, Err *err) {
    Racer *racer = reg_find(registry, id);
    int64_t time;
    int64_t points;
    if (racer == NULL) {
        err_set(err, "NOT_FOUND");
        return false;
    }
    if (racer->penalty >= 100 || racer->status == RS_BANNED) {
        err_set(err, "BANNED");
        return false;
    }
    time = dom_race_time(racer, laps, traffic, weather);
    points = dom_award_points(time);
    if (!jrn_record(journal, registry, err)) return false;
    racer->score += points;
    racer->runs += 1;
    if (racer->best_ms < 0 || time < racer->best_ms) racer->best_ms = time;
    racer->status = RS_RACED;
    out->time = time;
    out->points = points;
    out->racer = *racer;
    return true;
}

bool ops_penalty(Registry *registry, Journal *journal, const char *id, int points,
                 Racer *out, Err *err) {
    Racer *racer = reg_find(registry, id);
    if (racer == NULL) {
        err_set(err, "NOT_FOUND");
        return false;
    }
    if (!jrn_record(journal, registry, err)) return false;
    racer->penalty += points;
    racer->status = racer->penalty >= 100 ? RS_BANNED : RS_PENALTY;
    *out = *racer;
    return true;
}
