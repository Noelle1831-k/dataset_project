#include "common.h"

static const char *const REGISTER_KEYS[] = {"id", "zone", "threat", "stealth", "bounty", NULL};
static const char *const UPDATE_KEYS[] = {"id", "threat", "stealth", "bounty", "status", NULL};
static const char *const STATUS_CHOICES[] = {"ACTIVE", "NEUTRALIZED", "EVADED", NULL};

void ops_init(Engine *engine) {
    reg_init(&engine->reg);
    jrn_init(&engine->jrn);
}

int ops_register(Engine *engine, const Tokens *tokens, Lines *out, Err *err) {
    char id[16], zone[16], line[256];
    int64_t threat, stealth, bounty;
    Target target;
    if (!lex_validate(tokens, REGISTER_KEYS, REGISTER_KEYS, err)) return ST_BAD_ARG;
    if (!lex_id(lex_get(tokens, "id"), id, err) || !lex_zone(lex_get(tokens, "zone"), zone, err) ||
        !lex_uint(lex_get(tokens, "threat"), 0, 1000, &threat, err) ||
        !lex_uint(lex_get(tokens, "stealth"), 0, 1000, &stealth, err) ||
        !lex_uint(lex_get(tokens, "bounty"), 1, 999999, &bounty, err)) return ST_BAD_ARG;
    if (reg_get(&engine->reg, id) != NULL) { err_set(err, "EXISTS"); return ST_BAD_ARG; }
    if (!dom_make(id, zone, threat, stealth, bounty, "ACTIVE", &target, err)) return ST_BAD_ARG;
    if (!reg_add(&engine->reg, &target)) { err_set(err, "RANGE"); return ST_BAD_ARG; }
    jrn_record(&engine->jrn, id, "REGISTER", NULL, &target);
    snprintf(line, sizeof(line), "OK REGISTER id=%s count=%d", id, reg_count(&engine->reg));
    lines_push(out, line);
    return ST_OK;
}

int ops_update(Engine *engine, const Tokens *tokens, Lines *out, Err *err) {
    static const char *const REQUIRED[] = {"id", NULL};
    char id[16], status[16], line[256];
    const char *status_ptr = NULL;
    const Target *found;
    Target before, after;
    int64_t dt = 0, ds = 0, db = 0;
    int has_patch;
    if (!lex_validate(tokens, REQUIRED, UPDATE_KEYS, err)) return ST_BAD_ARG;
    if (!lex_id(lex_get(tokens, "id"), id, err)) return ST_BAD_ARG;
    found = reg_get(&engine->reg, id);
    if (found == NULL) { err_set(err, "NOTFOUND"); return ST_NOT_FOUND; }
    has_patch = lex_has(tokens, "threat") || lex_has(tokens, "stealth") ||
                lex_has(tokens, "bounty") || lex_has(tokens, "status");
    if (!has_patch) { err_set(err, "ARG"); return ST_BAD_ARG; }
    before = *found;
    if (lex_has(tokens, "threat") && !lex_signed(lex_get(tokens, "threat"), -1000, 1000, &dt, err)) return ST_BAD_ARG;
    if (lex_has(tokens, "stealth") && !lex_signed(lex_get(tokens, "stealth"), -1000, 1000, &ds, err)) return ST_BAD_ARG;
    if (lex_has(tokens, "bounty") && !lex_signed(lex_get(tokens, "bounty"), -999998, 999998, &db, err)) return ST_BAD_ARG;
    if (lex_has(tokens, "status")) {
        if (!lex_choice(lex_get(tokens, "status"), STATUS_CHOICES, status, err)) return ST_BAD_ARG;
        status_ptr = status;
    }
    if (!dom_patch(&before, dt, ds, db, status_ptr, &after, err)) return ST_BAD_ARG;
    reg_put(&engine->reg, &after);
    jrn_record(&engine->jrn, id, "UPDATE", &before, &after);
    snprintf(line, sizeof(line), "OK UPDATE id=%s threat=%lld stealth=%lld bounty=%lld status=%s",
        id, (long long)after.threat, (long long)after.stealth, (long long)after.bounty, after.status);
    lines_push(out, line);
    if (after.threat >= 800) {
        snprintf(line, sizeof(line), "ALERT HIGH_THREAT id=%s threat=%lld", id, (long long)after.threat);
        lines_push(out, line);
    }
    if (after.stealth >= 900) {
        snprintf(line, sizeof(line), "ALERT GHOST_PROTOCOL id=%s stealth=%lld", id, (long long)after.stealth);
        lines_push(out, line);
    }
    return ST_OK;
}

int ops_remove(Engine *engine, const Tokens *tokens, Lines *out, Err *err) {
    static const char *const REQUIRED[] = {"id", NULL};
    static const char *const ALLOWED[] = {"id", NULL};
    char id[16], line[256];
    Target before;
    if (!lex_validate(tokens, REQUIRED, ALLOWED, err)) return ST_BAD_ARG;
    if (!lex_id(lex_get(tokens, "id"), id, err)) return ST_BAD_ARG;
    if (!reg_remove(&engine->reg, id, &before)) { err_set(err, "NOTFOUND"); return ST_NOT_FOUND; }
    jrn_record(&engine->jrn, id, "REMOVE", &before, NULL);
    snprintf(line, sizeof(line), "OK REMOVE id=%s count=%d", id, reg_count(&engine->reg));
    lines_push(out, line);
    return ST_OK;
}

int ops_rollback(Engine *engine, const Tokens *tokens, Lines *out, Err *err) {
    static const char *const REQUIRED[] = {"steps", NULL};
    static const char *const ALLOWED[] = {"steps", NULL};
    JournalEntry batch[100];
    int64_t raw_steps;
    int steps, i;
    char line[256];
    if (!lex_validate(tokens, REQUIRED, ALLOWED, err)) return ST_BAD_ARG;
    if (!lex_uint(lex_get(tokens, "steps"), 1, 100, &raw_steps, err)) return ST_BAD_ARG;
    steps = (int)raw_steps;
    if (jrn_depth(&engine->jrn) == 0) { err_set(err, "EMPTY"); return ST_EMPTY; }
    if (steps > jrn_depth(&engine->jrn)) { err_set(err, "RANGE"); return ST_BAD_ARG; }
    steps = jrn_take(&engine->jrn, steps, batch);
    for (i = steps - 1; i >= 0; --i) {
        if (!batch[i].has_before) reg_remove(&engine->reg, batch[i].ident, NULL);
        else reg_put(&engine->reg, &batch[i].before);
    }
    snprintf(line, sizeof(line), "OK ROLLBACK steps=%d undone=%d count=%d journal=%d",
        steps, steps, reg_count(&engine->reg), jrn_depth(&engine->jrn));
    lines_push(out, line);
    return ST_OK;
}
