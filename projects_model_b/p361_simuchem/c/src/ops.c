#include "common.h"

static const char *DEFINE_KEYS[] = {"id", "atoms", "temp", "pressure",
                                    "catalyst"};
static const char *RUN_KEYS[] = {"id", "cycles"};
static const char *UPDATE_KEYS[] = {"id", "field", "value"};
static const char *REMOVE_KEYS[] = {"id"};
static const char *ROLLBACK_KEYS[] = {"steps"};

StatusCode ops_define(Engine *engine, const Request *request, Lines *out) {
    StatusCode status =
        lex_require_keys(request, DEFINE_KEYS, 5);
    if (status != ST_OK) {
        return status;
    }
    char ident[ID_MAX + 1];
    status = lex_id(request, ident);
    if (status != ST_OK) {
        return status;
    }
    int atoms = 0;
    int temp = 0;
    int pressure = 0;
    int catalyst = 0;
    if ((status = lex_int_req(request, "atoms", 1, 500, &atoms)) != ST_OK ||
        (status = lex_int_req(request, "temp", 0, 1000, &temp)) != ST_OK ||
        (status = lex_int_req(request, "pressure", 1, 1000,
                              &pressure)) != ST_OK ||
        (status = lex_int_req(request, "catalyst", 0, 100, &catalyst)) !=
            ST_OK) {
        return status;
    }
    if (reg_contains(engine->registry, ident)) {
        return ST_DUPLICATE;
    }
    Reaction item;
    dom_build(&item, ident, atoms, temp, pressure, catalyst);
    if (!jrn_record(engine->journal, engine->registry)) {
        return ST_STATE;
    }
    reg_add(engine->registry, &item);
    char buffer[512];
    snprintf(buffer, sizeof(buffer),
             "OK DEFINED id=%s atoms=%d temp=%d pressure=%d catalyst=%d"
             " score=%" PRId64,
             ident, atoms, temp, pressure, catalyst, item.score);
    txt_add(out, buffer);
    return ST_OK;
}

StatusCode ops_run(Engine *engine, const Request *request, Lines *out) {
    StatusCode status = lex_require_keys(request, RUN_KEYS, 2);
    if (status != ST_OK) {
        return status;
    }
    char ident[ID_MAX + 1];
    status = lex_id(request, ident);
    if (status != ST_OK) {
        return status;
    }
    int cycles = 0;
    status = lex_int_opt(request, "cycles", 1, 20, 1, &cycles);
    if (status != ST_OK) {
        return status;
    }
    Reaction *item = reg_get(engine->registry, ident);
    if (item == NULL) {
        return ST_NOT_FOUND;
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        return ST_STATE;
    }
    RunResult result = dom_simulate(item, cycles);
    char buffer[512];
    snprintf(buffer, sizeof(buffer),
             "OK RUN id=%s cycles=%d yield=%" PRId64 " energy=%" PRId64
             " score=%" PRId64 " runs=%d",
             ident, cycles, result.yield_bp, result.energy, result.score,
             item->runs);
    txt_add(out, buffer);
    return ST_OK;
}

StatusCode ops_update(Engine *engine, const Request *request, Lines *out) {
    StatusCode status = lex_require_keys(request, UPDATE_KEYS, 3);
    if (status != ST_OK) {
        return status;
    }
    char ident[ID_MAX + 1];
    status = lex_id(request, ident);
    if (status != ST_OK) {
        return status;
    }
    const char *field = lex_field(request, "field");
    if (field == NULL) {
        return ST_BAD_ARG;
    }
    int low = 0;
    int high = 0;
    if (!dom_field_limits(field, &low, &high)) {
        return ST_BAD_ARG;
    }
    int value = 0;
    status = lex_int_req(request, "value", low, high, &value);
    if (status != ST_OK) {
        return status;
    }
    Reaction *item = reg_get(engine->registry, ident);
    if (item == NULL) {
        return ST_NOT_FOUND;
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        return ST_STATE;
    }
    if (strcmp(field, "atoms") == 0) {
        item->atoms = value;
    } else if (strcmp(field, "temp") == 0) {
        item->temp = value;
    } else if (strcmp(field, "pressure") == 0) {
        item->pressure = value;
    } else {
        item->catalyst = value;
    }
    dom_rebalance(item);
    char buffer[512];
    snprintf(buffer, sizeof(buffer),
             "OK UPDATED id=%s field=%s value=%d score=%" PRId64, ident,
             field, value, item->score);
    txt_add(out, buffer);
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const Request *request, Lines *out) {
    StatusCode status = lex_require_keys(request, REMOVE_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    char ident[ID_MAX + 1];
    status = lex_id(request, ident);
    if (status != ST_OK) {
        return status;
    }
    if (reg_get(engine->registry, ident) == NULL) {
        return ST_NOT_FOUND;
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        return ST_STATE;
    }
    reg_remove(engine->registry, ident);
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "OK REMOVED id=%s", ident);
    txt_add(out, buffer);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Request *request, Lines *out) {
    StatusCode status = lex_require_keys(request, ROLLBACK_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    int steps = 0;
    status = lex_int_req(request, "steps", 1, 100, &steps);
    if (status != ST_OK) {
        return status;
    }
    if (!jrn_can_rollback(engine->journal, steps)) {
        return ST_STATE;
    }
    Reaction *state = NULL;
    int count = 0;
    int popped = jrn_rollback(engine->journal, steps, &state, &count);
    reg_replace(engine->registry, state, count);
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "OK ROLLBACK steps=%d rev=%" PRId64,
             popped, engine->journal->revision);
    txt_add(out, buffer);
    return ST_OK;
}
