#include "common.h"

Car dom_make_car(const char *id, const char *name, int64_t power, int64_t grip, int64_t weight) {
    Car car;
    memset(&car, 0, sizeof(car));
    memcpy(car.id, id, strlen(id) + 1);
    memcpy(car.name, name, strlen(name) + 1);
    car.power = power;
    car.grip = grip;
    car.weight = weight;
    return car;
}

int64_t dom_clamp(int64_t value, int64_t low, int64_t high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

int64_t dom_drift_score(int64_t power, int64_t grip, int64_t weight,
                        int64_t angle, int64_t combo, int64_t speed) {
    int64_t progress = power * 40 + grip * 35 + speed * 25;
    int64_t style = angle * 60 + combo * 300 + (TD_MAX_WEIGHT - weight) * 10;
    return (progress + style) / 10;
}

static StatusCode range_field(const Lexed *line, const char *key, int64_t low,
                              int64_t high, int64_t *out) {
    const char *text = lex_get(line, key);
    if (text == NULL) return ST_BAD_ARG;
    StatusCode status;
    *out = lex_decode_int(text, &status);
    if (status != ST_OK) return status;
    if (*out < low || *out > high) return ST_BAD_ARG;
    return ST_OK;
}

StatusCode dom_build_car(const Lexed *line, Car *out) {
    const char *id = lex_get(line, "car");
    const char *name = lex_get(line, "name");
    if (id == NULL || name == NULL) return ST_BAD_ARG;
    char clean_id[20];
    char clean_name[20];
    StatusCode status = lex_decode_text(id, clean_id, sizeof(clean_id), 16);
    if (status != ST_OK) return status;
    status = lex_decode_text(name, clean_name, sizeof(clean_name), 16);
    if (status != ST_OK) return status;
    int64_t power, grip, weight;
    status = range_field(line, "power", 0, 100, &power);
    if (status != ST_OK) return status;
    status = range_field(line, "grip", 0, 100, &grip);
    if (status != ST_OK) return status;
    status = range_field(line, "weight", 50, 100, &weight);
    if (status != ST_OK) return status;
    *out = dom_make_car(clean_id, clean_name, power, grip, weight);
    return ST_OK;
}

void dom_apply_tune(Car *car, int64_t power_delta, int64_t grip_delta) {
    car->power = dom_clamp(car->power + power_delta, 0, 100);
    car->grip = dom_clamp(car->grip + grip_delta, 0, 100);
    car->tunes += 1;
}

void dom_record_run(Car *car, int64_t score) {
    car->runs += 1;
    car->total += score;
    if (score > car->best) car->best = score;
    if (score >= TD_ALERT_SCORE) car->alert = true;
}
