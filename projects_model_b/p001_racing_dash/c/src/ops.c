#include "common.h"

StatusCode ops_init(Engine *engine, const char *track, int64_t laps,
                    char *out, size_t capacity)
{
    memset(engine, 0, sizeof(*engine));
    engine->race.initialized = true;
    snprintf(engine->race.track, sizeof(engine->race.track), "%s", track);
    engine->race.laps = laps;
    reg_reset(&engine->registry);
    jrn_clear(&engine->journal);
    snprintf(out, capacity, "OK INIT track=%s laps=%lld", track,
             (long long)laps);
    return ST_OK;
}

StatusCode ops_register(Engine *engine, const char *car_id, const char *name,
                        int64_t power, int64_t grip, char *out,
                        size_t capacity)
{
    Car car;
    if (!engine->race.initialized) {
        snprintf(out, capacity, "ERR NOT_INIT");
        return ST_BAD_ARG;
    }
    if (reg_find(&engine->registry, car_id) != NULL) {
        snprintf(out, capacity, "ERR DUPLICATE_CAR");
        return ST_BAD_ARG;
    }
    if (reg_count(&engine->registry) >= MAX_CARS) {
        snprintf(out, capacity, "ERR GRID_FULL");
        return ST_BAD_ARG;
    }
    car = dom_make_car(car_id, name, power, grip);
    jrn_record(&engine->journal, &engine->race, &engine->registry);
    reg_add(&engine->registry, &car);
    snprintf(out, capacity, "OK REGISTER car=%s", car_id);
    return ST_OK;
}

StatusCode ops_grid(Engine *engine, const char *car_id, int64_t lane,
                    char *out, size_t capacity)
{
    Car *car;
    if (!engine->race.initialized) {
        snprintf(out, capacity, "ERR NOT_INIT");
        return ST_BAD_ARG;
    }
    car = reg_find(&engine->registry, car_id);
    if (car == NULL) {
        snprintf(out, capacity, "ERR NOT_REGISTERED");
        return ST_NOT_FOUND;
    }
    if (car->gridded) {
        snprintf(out, capacity, "ERR ALREADY_GRIDDED");
        return ST_BAD_ARG;
    }
    jrn_record(&engine->journal, &engine->race, &engine->registry);
    car->gridded = true;
    car->lane = lane;
    snprintf(out, capacity, "OK GRID car=%s lane=%lld", car_id,
             (long long)lane);
    return ST_OK;
}

StatusCode ops_step(Engine *engine, int64_t ticks, char *out, size_t capacity)
{
    int64_t elapsed;
    if (!engine->race.initialized) {
        snprintf(out, capacity, "ERR NOT_INIT");
        return ST_BAD_ARG;
    }
    if (reg_count(&engine->registry) == 0) {
        snprintf(out, capacity, "ERR NO_CARS");
        return ST_EMPTY;
    }
    if (reg_gridded_count(&engine->registry) !=
        reg_count(&engine->registry)) {
        snprintf(out, capacity, "ERR NOT_READY");
        return ST_BAD_ARG;
    }
    if (reg_finished_count(&engine->registry) ==
        reg_count(&engine->registry)) {
        snprintf(out, capacity, "ERR RACE_OVER");
        return ST_BAD_ARG;
    }
    jrn_record(&engine->journal, &engine->race, &engine->registry);
    for (elapsed = 0; elapsed < ticks; elapsed++) {
        Car *cars[MAX_CARS];
        int count;
        int index;
        engine->race.tick++;
        count = reg_all(&engine->registry, cars, MAX_CARS);
        for (index = 0; index < count; index++) {
            if (dom_apply_tick(cars[index], engine->race.tick,
                               engine->race.laps)) {
                engine->race.finish_count++;
                cars[index]->finish_seq = engine->race.finish_count;
            }
        }
    }
    snprintf(out, capacity, "OK STEP n=%lld tick=%lld finished=%d",
             (long long)ticks, (long long)engine->race.tick,
             reg_finished_count(&engine->registry));
    return ST_OK;
}

StatusCode ops_attack(Engine *engine, const char *attacker_id,
                      const char *target_id, char *out, size_t capacity)
{
    Car *attacker;
    Car *target;
    const char *failure;
    int64_t gap;
    int64_t line;
    if (!engine->race.initialized) {
        snprintf(out, capacity, "ERR NOT_INIT");
        return ST_BAD_ARG;
    }
    attacker = reg_find(&engine->registry, attacker_id);
    target = reg_find(&engine->registry, target_id);
    if (attacker == NULL || target == NULL) {
        snprintf(out, capacity, "ERR NOT_REGISTERED");
        return ST_NOT_FOUND;
    }
    if (strcmp(attacker_id, target_id) == 0 || !attacker->gridded) {
        snprintf(out, capacity, "ERR BAD_TARGET");
        return ST_BAD_ARG;
    }
    failure = dom_attack_ready(attacker, target);
    if (failure != NULL) {
        snprintf(out, capacity, "ERR %s", failure);
        return ST_BAD_ARG;
    }
    gap = target->dist - attacker->dist;
    jrn_record(&engine->journal, &engine->race, &engine->registry);
    attacker->energy -= 15;
    attacker->dist += 250;
    target->dist -= 150;
    if (target->dist < 0) {
        target->dist = 0;
    }
    line = engine->race.laps * TRACK_LEN;
    if (attacker->dist >= line && attacker->status == CAR_ACTIVE) {
        attacker->dist = line;
        attacker->status = CAR_FINISHED;
        attacker->finish_tick = engine->race.tick;
        engine->race.finish_count++;
        attacker->finish_seq = engine->race.finish_count;
    }
    snprintf(out, capacity, "OK ATTACK car=%s target=%s gap=%lld energy=%lld",
             attacker_id, target_id, (long long)gap,
             (long long)attacker->energy);
    return ST_OK;
}

StatusCode ops_undo(Engine *engine, int64_t steps, char *out, size_t capacity)
{
    if (!jrn_undo(&engine->journal, steps, &engine->race,
                  &engine->registry)) {
        snprintf(out, capacity, "ERR EMPTY_HISTORY");
        return ST_EMPTY;
    }
    snprintf(out, capacity, "OK UNDO n=%lld tick=%lld cars=%d",
             (long long)steps, (long long)engine->race.tick,
             reg_count(&engine->registry));
    return ST_OK;
}
