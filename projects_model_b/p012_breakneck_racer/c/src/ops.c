#include "common.h"

const char *ops_assess(const Car *car) {
    if (car->damage >= 100) {
        return "retired";
    }
    if (car->damage >= 70) {
        return "critical";
    }
    if (car->speed >= 360) {
        return "overspeed";
    }
    if (car->grip <= 20) {
        return "unstable";
    }
    return "clear";
}

void ops_init(OpsEngine *ops, Registry *reg, Journal *journal) {
    ops->reg = reg;
    ops->jrn = journal;
}

bool ops_register(OpsEngine *ops, const ParsedLine *line, char *out, Error *err) {
    const char *required[] = {"car", "speed", "accel", "grip"};
    Car car;
    if (!lex_require(line, required, 4, NULL, 0, err)) {
        return false;
    }
    if (!dom_build_car(line, &car, err)) {
        return false;
    }
    if (reg_find(ops->reg, car.car_id) != NULL) {
        lex_error(err, "DUP");
        return false;
    }
    if (!reg_add(ops->reg, &car, err)) {
        return false;
    }
    jrn_record(ops->jrn, "REGISTER", car.car_id, NULL, 0);
    snprintf(out, OUT_LINE, "OK REGISTER car=%s", car.car_id);
    return true;
}

bool ops_tune(OpsEngine *ops, const ParsedLine *line, char *out, Error *err) {
    const char *required[] = {"car"};
    const char *optional[] = {"speed", "grip", "repair"};
    Car *car = NULL;
    int64_t dspeed = 0;
    int64_t dgrip = 0;
    int64_t repair = 0;
    if (!lex_require(line, required, 1, optional, 3, err)) {
        return false;
    }
    if (!reg_get(ops->reg, lex_get(line, "car"), &car, err)) {
        return false;
    }
    if (!lex_has(line, "speed") && !lex_has(line, "grip") && !lex_has(line, "repair")) {
        lex_error(err, "ARG");
        return false;
    }
    Car old = *car;
    if (lex_has(line, "speed") && !lex_int(lex_get(line, "speed"), -40, 40, &dspeed, err)) {
        return false;
    }
    if (lex_has(line, "grip") && !lex_int(lex_get(line, "grip"), -40, 40, &dgrip, err)) {
        return false;
    }
    if (lex_has(line, "repair") && !lex_int(lex_get(line, "repair"), 0, 40, &repair, err)) {
        return false;
    }
    int new_speed = car->speed + (int)dspeed;
    int new_grip = car->grip + (int)dgrip;
    if (new_speed < 100 || new_speed > 400 || new_grip < 10 || new_grip > 100) {
        lex_error(err, "RANGE");
        return false;
    }
    if (dspeed == 0 && dgrip == 0 && repair == 0) {
        lex_error(err, "NOOP");
        return false;
    }
    car->speed = new_speed;
    car->grip = new_grip;
    car->damage -= (int)repair;
    if (car->damage < 0) {
        car->damage = 0;
    }
    car->tune += 1;
    jrn_record(ops->jrn, "TUNE", car->car_id, &old, ops->reg->result_count);
    snprintf(out, OUT_LINE, "OK TUNE car=%s speed=%d grip=%d damage=%d tune=%d alert=%s",
             car->car_id, car->speed, car->grip, car->damage, car->tune, ops_assess(car));
    return true;
}

bool ops_race(OpsEngine *ops, const ParsedLine *line, char *out, Error *err) {
    const char *required[] = {"car", "track", "mode"};
    Car *car = NULL;
    RaceResult result;
    int new_damage = 0;
    if (!lex_require(line, required, 3, NULL, 0, err)) {
        return false;
    }
    if (!reg_get(ops->reg, lex_get(line, "car"), &car, err)) {
        return false;
    }
    if (!dom_build_result(car, lex_get(line, "track"), lex_get(line, "mode"),
                          &result, &new_damage, err)) {
        return false;
    }
    if (ops->reg->result_count >= REG_MAX_RESULTS) {
        lex_error(err, "LIMIT");
        return false;
    }
    Car old = *car;
    int before = ops->reg->result_count;
    dom_apply_result(car, &result, new_damage);
    if (!reg_append_result(ops->reg, &result, err)) {
        return false;
    }
    jrn_record(ops->jrn, "RACE", car->car_id, &old, before);
    snprintf(out, OUT_LINE,
             "OK RACE car=%s track=%s mode=%s points=%d ticks=%d damage=%d total=%d "
             "status=%s alert=%s",
             car->car_id, result.track, result.mode, result.points, result.ticks,
             result.damage, car->points, result.status, ops_assess(car));
    return true;
}
