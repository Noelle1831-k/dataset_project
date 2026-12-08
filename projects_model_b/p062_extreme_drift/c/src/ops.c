#include "common.h"

static void ops_commit(OperationEngine *engine, const char *kind)
{
    Snapshot snap;
    reg_snapshot(engine->registry, &snap);
    jrn_record(engine->journal, kind, &snap);
}

StatusCode ops_init(OperationEngine *engine, char **tokens, int count, Output *out)
{
    const TrackProfile *profile = NULL;
    int64_t grip = 0;
    StatusCode status = ST_OK;
    char line[OUT_LINE_MAX];
    Session *session = NULL;
    (void)count;
    profile = dom_track_profile(tokens[1]);
    if (profile == NULL) {
        return ST_BAD_ARG;
    }
    status = lex_parse_unsigned(tokens[2], 0, 1000, &grip);
    if (status != ST_OK) {
        return status;
    }
    ops_commit(engine, "INIT");
    session = &engine->registry->session;
    memset(session, 0, sizeof(*session));
    snprintf(session->track, sizeof(session->track), "%s", tokens[1]);
    session->surface_grip = grip;
    session->active = true;
    snprintf(line, sizeof(line), "OK INIT track=%s grip=%" PRId64, tokens[1], grip);
    out_push(out, line);
    return ST_OK;
}

StatusCode ops_register(OperationEngine *engine, char **tokens, int count, Output *out)
{
    int64_t grip = 0;
    int64_t power = 0;
    StatusCode status = ST_OK;
    DriftDriver driver;
    char line[OUT_LINE_MAX];
    (void)count;
    if (!lex_valid_id(tokens[1])) {
        return ST_BAD_ARG;
    }
    if (!dom_is_class(tokens[2])) {
        return ST_BAD_ARG;
    }
    status = lex_parse_unsigned(tokens[3], 0, 1000, &grip);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_unsigned(tokens[4], 0, 1000, &power);
    if (status != ST_OK) {
        return status;
    }
    status = dom_create_driver(tokens[1], tokens[2], grip, power, &driver);
    if (status != ST_OK) {
        return status;
    }
    ops_commit(engine, "REGISTER");
    status = reg_add(engine->registry, &driver);
    if (status != ST_OK) {
        return status;
    }
    snprintf(line, sizeof(line),
             "OK REGISTER id=%s class=%s grip=%" PRId64 " power=%" PRId64,
             tokens[1], tokens[2], grip, power);
    out_push(out, line);
    return ST_OK;
}

StatusCode ops_run(OperationEngine *engine, char **tokens, int count, Output *out)
{
    int64_t sector = 0;
    int64_t speed = 0;
    int64_t angle = 0;
    int64_t taps = 0;
    StatusCode status = ST_OK;
    Session session;
    DriftDriver *driver = NULL;
    RunResult result;
    Snapshot snap;
    char line[OUT_LINE_MAX];
    (void)count;
    if (!lex_valid_id(tokens[1])) {
        return ST_BAD_ARG;
    }
    status = lex_parse_unsigned(tokens[2], 1, 5, &sector);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_unsigned(tokens[3], 0, 400, &speed);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_unsigned(tokens[4], 0, 89, &angle);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_unsigned(tokens[5], 0, 9, &taps);
    if (status != ST_OK) {
        return status;
    }
    if (!engine->registry->session.active) {
        return ST_NO_SESSION;
    }
    session = engine->registry->session;
    driver = reg_get(engine->registry, tokens[1]);
    if (driver == NULL) {
        return ST_NO_DRIVER;
    }
    result = dom_score_run(driver, &session, sector, speed, angle, taps);
    if (driver->total > INT64_MAX - result.score) {
        return ST_OVERFLOW;
    }
    reg_snapshot(engine->registry, &snap);
    jrn_record(engine->journal, "RUN", &snap);
    driver->runs++;
    driver->total += result.score;
    if (result.score > driver->best) {
        driver->best = result.score;
    }
    if (result.spin) {
        driver->spins++;
    }
    snprintf(driver->grade, sizeof(driver->grade), "%s", result.grade);
    snprintf(line, sizeof(line),
             "OK RUN id=%s track=%s sector=%" PRId64 " score=%" PRId64
             " grade=%s total=%" PRId64 " spins=%" PRId64,
             tokens[1], session.track, sector, result.score, result.grade,
             driver->total, driver->spins);
    out_push(out, line);
    return ST_OK;
}

StatusCode ops_tune(OperationEngine *engine, char **tokens, int count, Output *out)
{
    int64_t grip_delta = 0;
    int64_t power_delta = 0;
    int64_t grip = 0;
    int64_t power = 0;
    StatusCode status = ST_OK;
    DriftDriver *driver = NULL;
    Snapshot snap;
    char line[OUT_LINE_MAX];
    (void)count;
    if (!lex_valid_id(tokens[1])) {
        return ST_BAD_ARG;
    }
    status = lex_parse_int(tokens[2], -400, 400, &grip_delta);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(tokens[3], -400, 400, &power_delta);
    if (status != ST_OK) {
        return status;
    }
    driver = reg_get(engine->registry, tokens[1]);
    if (driver == NULL) {
        return ST_NO_DRIVER;
    }
    grip = dom_clamp(driver->grip + grip_delta, 0, 1000);
    power = dom_clamp(driver->power + power_delta, 0, 1000);
    reg_snapshot(engine->registry, &snap);
    jrn_record(engine->journal, "TUNE", &snap);
    driver->grip = grip;
    driver->power = power;
    snprintf(line, sizeof(line), "OK TUNE id=%s grip=%" PRId64 " power=%" PRId64,
             tokens[1], grip, power);
    out_push(out, line);
    return ST_OK;
}

StatusCode ops_inspect(OperationEngine *engine, char **tokens, int count, Output *out)
{
    DriftDriver *driver = NULL;
    char line[OUT_LINE_MAX];
    (void)count;
    if (!lex_valid_id(tokens[1])) {
        return ST_BAD_ARG;
    }
    driver = reg_get(engine->registry, tokens[1]);
    if (driver == NULL) {
        return ST_NO_DRIVER;
    }
    snprintf(line, sizeof(line),
             "DRIVER id=%s class=%s grip=%" PRId64 " power=%" PRId64
             " runs=%" PRId64 " total=%" PRId64 " best=%" PRId64
             " tier=%s grade=%s spins=%" PRId64,
             driver->id, driver->car_class, driver->grip, driver->power,
             driver->runs, driver->total, driver->best, dom_tier_for(driver->total),
             driver->grade, driver->spins);
    out_push(out, line);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, char **tokens, int count, Output *out)
{
    int64_t steps = 0;
    int actual = 0;
    Snapshot restored;
    StatusCode status = ST_OK;
    char line[OUT_LINE_MAX];
    (void)count;
    status = lex_parse_unsigned(tokens[1], 1, 256, &steps);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rollback(engine->journal, steps, &actual, &restored);
    if (status != ST_OK) {
        return status;
    }
    reg_restore(engine->registry, &restored);
    snprintf(line, sizeof(line),
             "OK ROLLBACK steps=%d runs=%" PRId64 " drivers=%d",
             actual, reg_total_runs(engine->registry), reg_count(engine->registry));
    out_push(out, line);
    return ST_OK;
}
