#include "common.h"

static const char *TRACKS[] = {"city", "desert", "alpine"};
static const char *VEHICLES[] = {"bolt", "comet", "titan"};
static const char *REGISTER_KEYS[] = {"id", "track", "vehicle", "skill", "fuel", "boost"};
static const char *TUNE_KEYS[] = {"id", "skill", "fuel", "boost"};

static StatusCode capture(Engine *engine) {
    Racer *copy = NULL;
    size_t count = 0;
    StatusCode status = reg_snapshot(&engine->registry, &copy, &count);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(&engine->journal, copy, count, engine->tick);
    free(copy);
    return status;
}

StatusCode ops_init(Engine *engine) {
    memset(engine, 0, sizeof(*engine));
    StatusCode status = reg_init(&engine->registry);
    if (status != ST_OK) {
        return status;
    }
    return jrn_init(&engine->journal);
}

void ops_free(Engine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

StatusCode ops_register(Engine *engine, const Params *params) {
    StatusCode status = lex_reject_extra(params, REGISTER_KEYS, 6);
    if (status != ST_OK) {
        return status;
    }
    const char *required[] = {"id", "track", "vehicle"};
    status = lex_require(params, required, 3);
    if (status != ST_OK) {
        return status;
    }
    const char *id = NULL;
    const char *track = NULL;
    const char *vehicle = NULL;
    StatusCode id_status = lex_parse_id(lex_value(params, "id"), &id);
    if (id_status != ST_OK) {
        return id_status;
    }
    status = lex_parse_choice(lex_value(params, "track"), TRACKS, 3, &track);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_choice(lex_value(params, "vehicle"), VEHICLES, 3, &vehicle);
    if (status != ST_OK) {
        return status;
    }
    int64_t skill = 50;
    int64_t fuel = 100;
    int64_t boost = 0;
    const char *raw = lex_value(params, "skill");
    if (raw != NULL) {
        status = lex_parse_int(raw, 0, 100, &skill);
    }
    if (status == ST_OK && (raw = lex_value(params, "fuel")) != NULL) {
        status = lex_parse_int(raw, 0, 1000, &fuel);
    }
    if (status == ST_OK && (raw = lex_value(params, "boost")) != NULL) {
        status = lex_parse_int(raw, 0, 20, &boost);
    }
    if (status != ST_OK) {
        return status;
    }
    if (reg_contains(&engine->registry, id)) {
        return ST_DUPLICATE;
    }
    Racer racer;
    status = dom_make_racer(id, track, vehicle, skill, fuel, boost, &racer);
    if (status != ST_OK) {
        return status;
    }
    status = capture(engine);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(&engine->registry, &racer);
    if (status != ST_OK) {
        return status;
    }
    printf("OK REGISTER id=%s track=%s vehicle=%s\n", id, track, vehicle);
    return ST_OK;
}

StatusCode ops_tune(Engine *engine, const Params *params) {
    StatusCode status = lex_reject_extra(params, TUNE_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    const char *required[] = {"id"};
    status = lex_require(params, required, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *id = NULL;
    status = lex_parse_id(lex_value(params, "id"), &id);
    if (status != ST_OK) {
        return status;
    }
    bool has_skill = lex_value(params, "skill") != NULL;
    bool has_fuel = lex_value(params, "fuel") != NULL;
    bool has_boost = lex_value(params, "boost") != NULL;
    int64_t skill = 0;
    int64_t fuel = 0;
    int64_t boost = 0;
    if (has_skill) {
        status = lex_parse_int(lex_value(params, "skill"), 0, 100, &skill);
    }
    if (status == ST_OK && has_fuel) {
        status = lex_parse_int(lex_value(params, "fuel"), 0, 1000, &fuel);
    }
    if (status == ST_OK && has_boost) {
        status = lex_parse_int(lex_value(params, "boost"), 0, 20, &boost);
    }
    if (status != ST_OK) {
        return status;
    }
    if (!has_skill && !has_fuel && !has_boost) {
        return ST_BAD_ARG;
    }
    Racer *racer = reg_get(&engine->registry, id);
    if (racer == NULL) {
        return ST_NOT_FOUND;
    }
    status = capture(engine);
    if (status != ST_OK) {
        return status;
    }
    if (has_skill) {
        racer->skill = skill;
    }
    if (has_fuel) {
        racer->fuel = fuel;
    }
    if (has_boost) {
        racer->boost = boost;
    }
    printf("OK TUNE id=%s skill=%" PRId64 " fuel=%" PRId64 " boost=%" PRId64 "\n",
           id, racer->skill, racer->fuel, racer->boost);
    return ST_OK;
}

StatusCode ops_advance(Engine *engine, const Params *params) {
    StatusCode status = lex_reject_extra(params, (const char *[]){"steps"}, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *required[] = {"steps"};
    status = lex_require(params, required, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps = 0;
    status = lex_parse_int(lex_value(params, "steps"), 1, 100, &steps);
    if (status != ST_OK) {
        return status;
    }
    if (reg_active_count(&engine->registry) == 0) {
        return ST_EMPTY;
    }
    status = capture(engine);
    if (status != ST_OK) {
        return status;
    }
    for (int64_t step = 0; step < steps; ++step) {
        if (reg_active_count(&engine->registry) == 0) {
            break;
        }
        engine->tick += 1;
        for (size_t i = 0; i < reg_count(&engine->registry); ++i) {
            dom_advance_one(&engine->registry.items[i], engine->tick);
        }
    }
    printf("OK ADVANCE steps=%" PRId64 " tick=%" PRId64 " active=%zu\n",
           steps, engine->tick, reg_active_count(&engine->registry));
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const Params *params) {
    StatusCode status = lex_reject_extra(params, (const char *[]){"id"}, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *required[] = {"id"};
    status = lex_require(params, required, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *id = NULL;
    status = lex_parse_id(lex_value(params, "id"), &id);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_contains(&engine->registry, id)) {
        return ST_NOT_FOUND;
    }
    status = capture(engine);
    if (status != ST_OK) {
        return status;
    }
    Racer removed;
    status = reg_remove(&engine->registry, id, &removed);
    if (status != ST_OK) {
        return status;
    }
    printf("OK REMOVE id=%s\n", id);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Params *params) {
    StatusCode status = lex_reject_extra(params, (const char *[]){"steps"}, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *required[] = {"steps"};
    status = lex_require(params, required, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps = 0;
    status = lex_parse_int(lex_value(params, "steps"), 1, 50, &steps);
    if (status != ST_OK) {
        return status;
    }
    if (jrn_size(&engine->journal) == 0) {
        return ST_EMPTY;
    }
    if ((size_t)steps > jrn_size(&engine->journal)) {
        return ST_RANGE;
    }
    Frame frame;
    status = jrn_restore(&engine->journal, (size_t)steps, &frame);
    if (status != ST_OK) {
        return status;
    }
    status = reg_replace(&engine->registry, frame.racers, frame.count);
    if (status != ST_OK) {
        free(frame.racers);
        return status;
    }
    engine->tick = frame.tick;
    free(frame.racers);
    printf("OK ROLLBACK restored=%" PRId64 " tick=%" PRId64 "\n", steps, engine->tick);
    return ST_OK;
}
