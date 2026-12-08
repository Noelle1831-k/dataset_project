#include "common.h"

static StatusCode bad_argument(Response *response) {
    resp_clear(response);
    resp_addf(response, "ERR ARG");
    return ST_BAD_ARG;
}

static bool resolve_ident(const LexFields *fields, char output[13]) {
    const char *raw = lex_field(fields, "id");
    if (!lex_is_ident(raw)) {
        return false;
    }
    size_t index;
    for (index = 0; raw[index] != '\0'; index++) {
        char ch = raw[index];
        output[index] = ch >= 'A' && ch <= 'Z' ? (char)(ch - 'A' + 'a') : ch;
    }
    output[index] = '\0';
    return true;
}

static bool read_attrs(const LexFields *fields, int64_t *grip, int64_t *power,
                       int64_t *style) {
    return lex_parse_i64(lex_field(fields, "grip"), 0, 100, grip) &&
           lex_parse_i64(lex_field(fields, "power"), 0, 100, power) &&
           lex_parse_i64(lex_field(fields, "style"), 0, 100, style);
}

StatusCode ops_register(OpsEngine *engine, const LexFields *fields, Response *response) {
    const char *required[] = {"id", "car", "grip", "power", "style"};
    char id[13];
    char car[13];
    int64_t grip;
    int64_t power;
    int64_t style;
    Driver driver;
    if (!lex_require(fields, required, 5, NULL, 0) || !resolve_ident(fields, id)) {
        return bad_argument(response);
    }
    if (!dom_normalize_car(lex_field(fields, "car"), car) ||
        !read_attrs(fields, &grip, &power, &style)) {
        return bad_argument(response);
    }
    if (reg_find(engine->registry, id) != NULL) {
        resp_clear(response);
        resp_addf(response, "ERR EXISTS");
        return ST_BAD_ARG;
    }
    driver = dom_build_driver(id, car, grip, power, style);
    jrn_record(engine->journal, "REGISTER", id, NULL);
    if (!reg_add(engine->registry, &driver)) {
        return bad_argument(response);
    }
    resp_clear(response);
    resp_addf(response, "OK REGISTER %s", id);
    return ST_OK;
}

StatusCode ops_tune(OpsEngine *engine, const LexFields *fields, Response *response) {
    const char *required[] = {"id", "grip", "power", "style"};
    char id[13];
    int64_t grip;
    int64_t power;
    int64_t style;
    Driver *driver;
    if (!lex_require(fields, required, 4, NULL, 0) || !resolve_ident(fields, id)) {
        return bad_argument(response);
    }
    driver = reg_find(engine->registry, id);
    if (driver == NULL) {
        resp_clear(response);
        resp_addf(response, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (!read_attrs(fields, &grip, &power, &style)) {
        return bad_argument(response);
    }
    jrn_record(engine->journal, "TUNE", id, driver);
    driver->grip = grip;
    driver->power = power;
    driver->style = style;
    resp_clear(response);
    resp_addf(response, "OK TUNE %s grip=%" PRId64 " power=%" PRId64 " style=%" PRId64,
              id, grip, power, style);
    return ST_OK;
}

StatusCode ops_run(OpsEngine *engine, const LexFields *fields, Response *response) {
    const char *required[] = {"id", "track", "entry", "angle", "combo", "clean"};
    char id[13];
    char track[13];
    int64_t entry;
    int64_t angle;
    int64_t combo;
    int64_t clean;
    int64_t points;
    Driver *driver;
    if (!lex_require(fields, required, 6, NULL, 0) || !resolve_ident(fields, id)) {
        return bad_argument(response);
    }
    driver = reg_find(engine->registry, id);
    if (driver == NULL) {
        resp_clear(response);
        resp_addf(response, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (!dom_normalize_track(lex_field(fields, "track"), track) ||
        !lex_parse_i64(lex_field(fields, "entry"), 10, 200, &entry) ||
        !lex_parse_i64(lex_field(fields, "angle"), 5, 90, &angle) ||
        !lex_parse_i64(lex_field(fields, "combo"), 0, 10, &combo) ||
        !lex_parse_i64(lex_field(fields, "clean"), 0, 1, &clean)) {
        return bad_argument(response);
    }
    points = dom_score_run(driver, track, entry, angle, combo, clean);
    jrn_record(engine->journal, "RUN", id, driver);
    dom_apply_run(driver, points);
    resp_clear(response);
    resp_addf(response, "OK RUN %s score=%" PRId64 " best=%" PRId64 " runs=%" PRId64,
              id, points, driver->best, driver->runs);
    return ST_OK;
}

StatusCode ops_undo(OpsEngine *engine, Response *response) {
    JournalEntry entry;
    if (!jrn_pop(engine->journal, &entry)) {
        resp_clear(response);
        resp_addf(response, "ERR EMPTY");
        return ST_EMPTY;
    }
    if (entry.existed) {
        reg_restore(engine->registry, &entry.before);
    } else {
        reg_remove(engine->registry, entry.id);
    }
    resp_clear(response);
    resp_addf(response, "OK UNDO %s %s", entry.kind, entry.id);
    return ST_OK;
}
