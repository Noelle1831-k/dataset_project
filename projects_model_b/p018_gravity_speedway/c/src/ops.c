#include "common.h"

static const char *CRAFTS[] = {"VECTOR", "PHOTON", "NEBULA"};
static const char *STATUSES[] = {"READY", "ACTIVE", "LOW", "FINISHED"};
static const char *REGISTER_KEYS[] = {"id", "craft", "accel", "handling"};
static const char *RUN_KEYS[] = {"id", "throttle", "steer"};
static const char *TUNE_KEYS[] = {"id", "accel", "handling"};
static const char *ROLLBACK_KEYS[] = {"n"};
static const char *FILTER_KEYS[] = {"craft", "status"};
static const char *BOARD_KEYS[] = {"limit", "craft", "status", "stats"};

void ops_emit_error(Response *response, StatusCode status) {
    switch (status) {
        case ST_SYNTAX:
            resp_add(response, "ERR SYNTAX");
            break;
        case ST_NOT_FOUND:
            resp_add(response, "ERR NOT_FOUND");
            break;
        case ST_DUPLICATE:
            resp_add(response, "ERR DUPLICATE");
            break;
        case ST_ROLLBACK:
            resp_add(response, "ERR ROLLBACK");
            break;
        case ST_ENERGY:
            resp_add(response, "ERR ENERGY");
            break;
        case ST_FINISHED:
            resp_add(response, "ERR FINISHED");
            break;
        case ST_CAPACITY:
            resp_add(response, "ERR CAPACITY");
            break;
        case ST_UNKNOWN:
            resp_add(response, "ERR UNKNOWN_CMD");
            break;
        default:
            resp_add(response, "ERR BAD_ARG");
            break;
    }
}

StatusCode ops_register(Engine *engine, const FieldMap *fields, Response *response) {
    StatusCode status = lex_validate(fields, REGISTER_KEYS, 4, REGISTER_KEYS, 4);
    if (status != ST_OK) {
        ops_emit_error(response, status);
        return status;
    }
    const char *id = lex_get(fields, "id");
    char craft[VALUE_LEN];
    int64_t accel = 0;
    int64_t handling = 0;
    if (!lex_identifier(id) ||
        !lex_choice(lex_get(fields, "craft"), CRAFTS, 3, craft) ||
        !lex_parse_int(lex_get(fields, "accel"), 1, 20, &accel) ||
        !lex_parse_int(lex_get(fields, "handling"), 1, 20, &handling)) {
        ops_emit_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (reg_get(&engine->registry, id) != NULL) {
        ops_emit_error(response, ST_DUPLICATE);
        return ST_DUPLICATE;
    }
    if (reg_count(&engine->registry) >= MAX_RACERS) {
        ops_emit_error(response, ST_CAPACITY);
        return ST_CAPACITY;
    }
    jrn_record(&engine->journal, &engine->registry);
    Racer racer = dom_build(id, craft, accel, handling);
    reg_add(&engine->registry, &racer);
    resp_add(response, "OK REGISTER id=%s craft=%s accel=%" PRId64 " handling=%" PRId64,
             id, craft, accel, handling);
    return ST_OK;
}

StatusCode ops_run(Engine *engine, const FieldMap *fields, Response *response) {
    StatusCode status = lex_validate(fields, RUN_KEYS, 3, RUN_KEYS, 3);
    if (status != ST_OK) {
        ops_emit_error(response, status);
        return status;
    }
    Racer *racer = reg_get(&engine->registry, lex_get(fields, "id"));
    if (racer == NULL) {
        ops_emit_error(response, ST_NOT_FOUND);
        return ST_NOT_FOUND;
    }
    int64_t throttle = 0;
    int64_t steer = 0;
    if (!lex_parse_int(lex_get(fields, "throttle"), 1, 10, &throttle) ||
        !lex_parse_int(lex_get(fields, "steer"), -5, 5, &steer)) {
        ops_emit_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (strcmp(racer->status, "FINISHED") == 0) {
        ops_emit_error(response, ST_FINISHED);
        return ST_FINISHED;
    }
    int64_t cost = dom_cost(racer, throttle, steer);
    if (cost > racer->energy) {
        ops_emit_error(response, ST_ENERGY);
        return ST_ENERGY;
    }
    jrn_record(&engine->journal, &engine->registry);
    int64_t gain = dom_gain(racer, throttle, steer);
    racer->distance += gain;
    racer->energy -= cost;
    racer->runs++;
    if (gain > racer->best_gain) {
        racer->best_gain = gain;
    }
    strcpy(racer->status, dom_status_for(racer->distance, racer->energy));
    resp_add(response,
             "OK RUN id=%s gain=%" PRId64 " distance=%" PRId64
             " energy=%" PRId64 " status=%s",
             racer->id, gain, racer->distance, racer->energy, racer->status);
    return ST_OK;
}

StatusCode ops_tune(Engine *engine, const FieldMap *fields, Response *response) {
    StatusCode status = lex_validate(fields, TUNE_KEYS, 3, TUNE_KEYS, 1);
    if (status != ST_OK) {
        ops_emit_error(response, status);
        return status;
    }
    if (!lex_has(fields, "accel") && !lex_has(fields, "handling")) {
        ops_emit_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    Racer *racer = reg_get(&engine->registry, lex_get(fields, "id"));
    int64_t accel = 0;
    int64_t handling = 0;
    bool accel_valid = true;
    bool handling_valid = true;
    if (lex_has(fields, "accel")) {
        accel_valid = lex_parse_int(lex_get(fields, "accel"), 1, 20, &accel);
    }
    if (lex_has(fields, "handling")) {
        handling_valid = lex_parse_int(lex_get(fields, "handling"), 1, 20, &handling);
    }
    if (racer == NULL) {
        ops_emit_error(response, ST_NOT_FOUND);
        return ST_NOT_FOUND;
    }
    if (!accel_valid || !handling_valid) {
        ops_emit_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (strcmp(racer->status, "FINISHED") == 0) {
        ops_emit_error(response, ST_FINISHED);
        return ST_FINISHED;
    }
    jrn_record(&engine->journal, &engine->registry);
    if (lex_has(fields, "accel")) {
        racer->accel = accel;
    }
    if (lex_has(fields, "handling")) {
        racer->handling = handling;
    }
    resp_add(response, "OK TUNE id=%s accel=%" PRId64 " handling=%" PRId64,
             racer->id, racer->accel, racer->handling);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const FieldMap *fields, Response *response) {
    StatusCode status = lex_validate(fields, ROLLBACK_KEYS, 1, ROLLBACK_KEYS, 1);
    if (status != ST_OK) {
        ops_emit_error(response, status);
        return status;
    }
    int64_t count = 0;
    if (!lex_parse_int(lex_get(fields, "n"), 1, 32, &count)) {
        ops_emit_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    Registry target;
    if (!jrn_rollback(&engine->journal, (int)count, &target)) {
        ops_emit_error(response, ST_ROLLBACK);
        return ST_ROLLBACK;
    }
    reg_restore(&engine->registry, &target);
    resp_add(response,
             "OK ROLLBACK n=%" PRId64 " remaining=%d racers=%d",
             count, jrn_depth(&engine->journal), reg_count(&engine->registry));
    return ST_OK;
}

static bool resolve_filters(const FieldMap *fields, char *craft, char *status,
                            Response *response) {
    strcpy(craft, "");
    strcpy(status, "");
    if (lex_has(fields, "craft") &&
        !lex_choice(lex_get(fields, "craft"), CRAFTS, 3, craft)) {
        ops_emit_error(response, ST_BAD_ARG);
        return false;
    }
    if (lex_has(fields, "status") &&
        !lex_choice(lex_get(fields, "status"), STATUSES, 4, status)) {
        ops_emit_error(response, ST_BAD_ARG);
        return false;
    }
    return true;
}

StatusCode ops_filter(Engine *engine, const FieldMap *fields, Response *response) {
    StatusCode status = lex_validate(fields, FILTER_KEYS, 2, NULL, 0);
    if (status != ST_OK) {
        ops_emit_error(response, status);
        return status;
    }
    char craft[VALUE_LEN];
    char state[VALUE_LEN];
    if (!resolve_filters(fields, craft, state, response)) {
        return ST_BAD_ARG;
    }
    Racer *found[MAX_RACERS];
    int count = srch_collect(&engine->registry, craft, state, found, MAX_RACERS);
    for (int index = 0; index < count; index++) {
        char line[OUT_LINE_LEN];
        srch_render(found[index], line, sizeof(line));
        resp_add(response, "%s", line);
    }
    resp_add(response, "END FILTER count=%d", count);
    return ST_OK;
}

StatusCode ops_leaderboard(Engine *engine, const FieldMap *fields, Response *response) {
    StatusCode status = lex_validate(fields, BOARD_KEYS, 4, NULL, 0);
    if (status != ST_OK) {
        ops_emit_error(response, status);
        return status;
    }
    int64_t limit = 64;
    int64_t stats = 0;
    if (lex_has(fields, "limit") &&
        !lex_parse_int(lex_get(fields, "limit"), 1, 64, &limit)) {
        ops_emit_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (lex_has(fields, "stats") &&
        !lex_parse_int(lex_get(fields, "stats"), 0, 1, &stats)) {
        ops_emit_error(response, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    char craft[VALUE_LEN];
    char state[VALUE_LEN];
    if (!resolve_filters(fields, craft, state, response)) {
        return ST_BAD_ARG;
    }
    Racer *matched[MAX_RACERS];
    int matched_count = srch_collect(&engine->registry, craft, state, matched, MAX_RACERS);
    Racer *ranked[MAX_RACERS];
    srch_rank(matched, matched_count, (int)limit, ranked);
    int shown = matched_count < (int)limit ? matched_count : (int)limit;
    for (int index = 0; index < shown; index++) {
        resp_add(response,
                 "RANK position=%d id=%s distance=%" PRId64
                 " best=%" PRId64 " runs=%" PRId64 " status=%s",
                 index + 1, ranked[index]->id, ranked[index]->distance,
                 ranked[index]->best_gain, ranked[index]->runs,
                 ranked[index]->status);
    }
    if (stats == 1) {
        Metrics metrics;
        char line[OUT_LINE_LEN];
        met_summarize(matched, matched_count, &metrics);
        met_render(&metrics, line, sizeof(line));
        resp_add(response, "%s", line);
    }
    resp_add(response, "END LEADERBOARD count=%d", matched_count);
    return ST_OK;
}
