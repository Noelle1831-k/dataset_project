#include "common.h"

static void ops_error(Response *response, StatusCode status) {
    response->ok = false;
    response->count = 0;
    snprintf(response->lines[0], DRC_LINE_MAX, "ERR %s", lex_status_text(status));
    response->count = 1;
}

static void ops_line(Response *response, const char *text) {
    if (response->count >= DRC_MAX_LINES) {
        return;
    }
    snprintf(response->lines[response->count], DRC_LINE_MAX, "%s", text);
    response->count += 1;
}

void ops_init_engine(Engine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
    engine->initialized = false;
    engine->track = 0;
}

StatusCode ops_init(Engine *engine, const FieldSet *fields, Response *response) {
    static const char *const required[] = {"track"};
    int64_t track;
    StatusCode error = ST_SYNTAX;
    if (!lex_exact_keys(fields, required, 1, NULL, 0, &error)) {
        ops_error(response, error);
        return error;
    }
    if (!lex_decode_int(lex_field(fields, "track"), 200, 2000, &track)) {
        ops_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    reg_clear(&engine->registry);
    jrn_clear(&engine->journal);
    engine->track = track;
    engine->initialized = true;
    jrn_record(&engine->journal, &engine->registry);
    response->ok = true;
    response->count = 0;
    snprintf(response->lines[response->count], DRC_LINE_MAX, "OK INIT track=%" PRId64, track);
    response->count = 1;
    return ST_OK;
}

StatusCode ops_register(Engine *engine, const FieldSet *fields, Response *response) {
    static const char *const required[] = {"id", "accel", "top", "grip"};
    char id[DRC_ID_MAX];
    char class_name[16];
    int64_t accel;
    int64_t top;
    int64_t grip;
    Racer racer;
    StatusCode error = ST_SYNTAX;
    if (!lex_exact_keys(fields, required, 4, NULL, 0, &error)) {
        ops_error(response, error);
        return error;
    }
    if (!lex_decode_id(lex_field(fields, "id"), id, sizeof id)) {
        ops_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (!lex_decode_int(lex_field(fields, "accel"), 1, 100, &accel) ||
        !lex_decode_int(lex_field(fields, "top"), 100, 400, &top) ||
        !lex_decode_int(lex_field(fields, "grip"), 1, 100, &grip)) {
        ops_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (reg_find(&engine->registry, id) != NULL) {
        ops_error(response, ST_DUPLICATE_ID);
        return ST_DUPLICATE_ID;
    }
    if (reg_count(&engine->registry) >= DRC_MAX_RACERS) {
        ops_error(response, ST_CAPACITY);
        return ST_CAPACITY;
    }
    memset(&racer, 0, sizeof racer);
    snprintf(racer.id, sizeof racer.id, "%s", id);
    racer.accel = accel;
    racer.top = top;
    racer.grip = grip;
    racer.best = -1;
    if (reg_add(&engine->registry, &racer) != ST_OK) {
        ops_error(response, ST_CAPACITY);
        return ST_CAPACITY;
    }
    jrn_record(&engine->journal, &engine->registry);
    dom_classify(accel, top, grip, class_name, sizeof class_name);
    response->ok = true;
    response->count = 0;
    snprintf(response->lines[0], DRC_LINE_MAX, "OK REGISTER id=%s class=%s", id, class_name);
    response->count = 1;
    return ST_OK;
}

StatusCode ops_loadout(Engine *engine, const FieldSet *fields, Response *response) {
    static const char *const required[] = {"id", "nitro"};
    char id[DRC_ID_MAX];
    int64_t nitro;
    Racer *racer;
    StatusCode error = ST_SYNTAX;
    if (!lex_exact_keys(fields, required, 2, NULL, 0, &error)) {
        ops_error(response, error);
        return error;
    }
    if (!lex_decode_id(lex_field(fields, "id"), id, sizeof id)) {
        ops_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (!lex_decode_int(lex_field(fields, "nitro"), 0, DRC_MAX_NITRO, &nitro)) {
        ops_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    racer = reg_find(&engine->registry, id);
    if (racer == NULL) {
        ops_error(response, ST_NOT_FOUND);
        return ST_NOT_FOUND;
    }
    racer->nitro = nitro;
    jrn_record(&engine->journal, &engine->registry);
    response->ok = true;
    response->count = 0;
    snprintf(response->lines[0], DRC_LINE_MAX, "OK LOADOUT id=%s nitro=%" PRId64, id, nitro);
    response->count = 1;
    return ST_OK;
}

StatusCode ops_run(Engine *engine, const FieldSet *fields, Response *response) {
    static const char *const required[] = {"id"};
    char id[DRC_ID_MAX];
    int64_t ticks;
    int64_t score;
    int64_t previous_best;
    Racer *racer;
    StatusCode error = ST_SYNTAX;
    if (!lex_exact_keys(fields, required, 1, NULL, 0, &error)) {
        ops_error(response, error);
        return error;
    }
    if (!lex_decode_id(lex_field(fields, "id"), id, sizeof id)) {
        ops_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    racer = reg_find(&engine->registry, id);
    if (racer == NULL) {
        ops_error(response, ST_NOT_FOUND);
        return ST_NOT_FOUND;
    }
    previous_best = racer->best;
    dom_register_run(racer, engine->track, &ticks, &score);
    jrn_record(&engine->journal, &engine->registry);
    response->ok = true;
    response->count = 0;
    snprintf(response->lines[0], DRC_LINE_MAX,
             "OK RUN id=%s ticks=%" PRId64 " score=%" PRId64 " best=%" PRId64,
             id, ticks, score, racer->best);
    response->count = 1;
    if (previous_best < 0 || ticks < previous_best) {
        snprintf(response->lines[1], DRC_LINE_MAX, "ALERT id=%s kind=RECORD_PACE", id);
        response->count = 2;
    } else if (racer->nitro > 0) {
        snprintf(response->lines[1], DRC_LINE_MAX, "ALERT id=%s kind=NITRO_BURN", id);
        response->count = 2;
    }
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const FieldSet *fields, Response *response) {
    static const char *const required[] = {"steps"};
    int64_t steps;
    StatusCode error = ST_SYNTAX;
    if (!lex_exact_keys(fields, required, 1, NULL, 0, &error)) {
        ops_error(response, error);
        return error;
    }
    if (!lex_decode_int(lex_field(fields, "steps"), 1, 64, &steps)) {
        ops_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (!jrn_rollback(&engine->journal, &engine->registry, steps)) {
        ops_error(response, ST_ROLLBACK_EMPTY);
        return ST_ROLLBACK_EMPTY;
    }
    response->ok = true;
    response->count = 0;
    snprintf(response->lines[0], DRC_LINE_MAX,
             "OK ROLLBACK steps=%" PRId64 " racers=%d", steps, reg_count(&engine->registry));
    response->count = 1;
    return ST_OK;
}

StatusCode ops_leaderboard(Engine *engine, const FieldSet *fields, Response *response) {
    static const char *const optional[] = {"limit", "min_top"};
    int64_t limit = 10;
    int64_t min_top = 0;
    bool has_min_top = lex_field(fields, "min_top") != NULL;
    RacerList racers;
    RacerList ranked;
    char summary[DRC_LINE_MAX];
    StatusCode error = ST_SYNTAX;
    if (!lex_exact_keys(fields, NULL, 0, optional, 2, &error)) {
        ops_error(response, error);
        return error;
    }
    if (lex_field(fields, "limit") != NULL &&
        !lex_decode_int(lex_field(fields, "limit"), 1, 64, &limit)) {
        ops_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (has_min_top && !lex_decode_int(lex_field(fields, "min_top"), 100, 400, &min_top)) {
        ops_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    reg_sorted(&engine->registry, &racers);
    srch_rank(&racers, limit, has_min_top, min_top, &ranked);
    if (ranked.count == 0) {
        ops_error(response, ST_EMPTY);
        return ST_EMPTY;
    }
    met_summary(&ranked, summary, sizeof summary);
    response->ok = true;
    response->count = 0;
    ops_line(response, summary);
    met_append_rank(response, &ranked);
    return ST_OK;
}

StatusCode ops_execute(Engine *engine, const char *command, const FieldSet *fields, Response *response) {
    if (strcmp(command, "INIT") == 0) {
        return ops_init(engine, fields, response);
    }
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(engine, fields, response);
    }
    if (strcmp(command, "LOADOUT") == 0) {
        return ops_loadout(engine, fields, response);
    }
    if (strcmp(command, "RUN") == 0) {
        return ops_run(engine, fields, response);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(engine, fields, response);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return ops_leaderboard(engine, fields, response);
    }
    ops_error(response, ST_UNKNOWN_CMD);
    return ST_UNKNOWN_CMD;
}
