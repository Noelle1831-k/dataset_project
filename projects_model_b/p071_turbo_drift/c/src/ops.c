#include "common.h"

static const char *const REGISTER_KEYS[] = {"car", "name", "power", "grip", "weight"};
static const char *const TUNE_KEYS[] = {"car", "power", "grip"};
static const char *const RUN_KEYS[] = {"car", "angle", "combo", "speed"};

StatusCode ops_register(Registry *reg, Journal *journal, const Lexed *line, RegisterResult *out) {
    StatusCode status = lex_require(line, REGISTER_KEYS, 5, NULL, 0);
    if (status != ST_OK) return status;
    Car car;
    status = dom_build_car(line, &car);
    if (status != ST_OK) return status;
    if (reg_has(reg, car.id)) return ST_DUPLICATE;
    if (!jrn_capture(journal, reg)) return ST_BAD_ARG;
    if (!reg_add(reg, &car)) return ST_BAD_ARG;
    memcpy(out->car, car.id, strlen(car.id) + 1);
    memcpy(out->name, car.name, strlen(car.name) + 1);
    return ST_OK;
}

StatusCode ops_tune(Registry *reg, Journal *journal, const Lexed *line, TuneResult *out) {
    StatusCode status = lex_require(line, TUNE_KEYS, 3, NULL, 0);
    if (status != ST_OK) return status;
    status = lex_decode_text(lex_get(line, "car"), out->car, sizeof(out->car), 16);
    if (status != ST_OK) return status;
    int64_t power_delta = lex_decode_int(lex_get(line, "power"), &status);
    if (status != ST_OK) return status;
    int64_t grip_delta = lex_decode_int(lex_get(line, "grip"), &status);
    if (status != ST_OK) return status;
    if (power_delta < -40 || power_delta > 40 || grip_delta < -40 || grip_delta > 40) {
        return ST_BAD_ARG;
    }
    Car *car = reg_get(reg, out->car);
    if (car == NULL) return ST_NOT_FOUND;
    if (!jrn_capture(journal, reg)) return ST_BAD_ARG;
    dom_apply_tune(car, power_delta, grip_delta);
    out->power = car->power;
    out->grip = car->grip;
    return ST_OK;
}

StatusCode ops_run(Registry *reg, Journal *journal, const Lexed *line, RunResult *out) {
    StatusCode status = lex_require(line, RUN_KEYS, 4, NULL, 0);
    if (status != ST_OK) return status;
    status = lex_decode_text(lex_get(line, "car"), out->car, sizeof(out->car), 16);
    if (status != ST_OK) return status;
    int64_t angle = lex_decode_int(lex_get(line, "angle"), &status);
    if (status != ST_OK) return status;
    int64_t combo = lex_decode_int(lex_get(line, "combo"), &status);
    if (status != ST_OK) return status;
    int64_t speed = lex_decode_int(lex_get(line, "speed"), &status);
    if (status != ST_OK) return status;
    if (angle < 0 || angle > 90 || combo < 0 || combo > 10 || speed < 0 || speed > 200) {
        return ST_BAD_ARG;
    }
    Car *car = reg_get(reg, out->car);
    if (car == NULL) return ST_NOT_FOUND;
    if (!jrn_capture(journal, reg)) return ST_BAD_ARG;
    int64_t score = dom_drift_score(car->power, car->grip, car->weight, angle, combo, speed);
    dom_record_run(car, score);
    reg_note_run(reg);
    out->score = score;
    out->best = car->best;
    out->runs = car->runs;
    return ST_OK;
}
