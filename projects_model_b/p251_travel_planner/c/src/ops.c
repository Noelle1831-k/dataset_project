#include "common.h"

static const char *CREATE_KEYS[] = {"id", "from", "to", "mode", "distance", "budget",
                                    "priority"};
static const char *REQUIRED_KEYS[] = {"id", "from", "to", "mode", "distance", "budget"};
static const char *UPDATE_KEYS[] = {"id", "from", "to", "mode", "distance", "budget",
                                    "priority"};
static const char *REMOVE_KEYS[] = {"id"};

StatusCode ops_create(Engine *engine, const Fields *fields, Lines *out) {
    char id[MAX_ID + 1];
    char origin[MAX_CODE + 1];
    char dest[MAX_CODE + 1];
    char buf[256];
    char line[320];
    Mode mode;
    int64_t distance;
    int64_t budget;
    int64_t priority;
    Route route;
    StatusCode st;
    st = lex_allow_only(fields, CREATE_KEYS, 7);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(fields, REQUIRED_KEYS, 6);
    if (st != ST_OK) {
        return st;
    }
    st = lex_id(fields, "id", id, sizeof id);
    if (st != ST_OK) {
        return st;
    }
    st = lex_code(fields, "from", origin, sizeof origin);
    if (st != ST_OK) {
        return st;
    }
    st = lex_code(fields, "to", dest, sizeof dest);
    if (st != ST_OK) {
        return st;
    }
    st = lex_mode(fields, "mode", &mode);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "distance", 0, 20000, true, 0, &distance);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "budget", 0, 10000000, true, 0, &budget);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "priority", 0, 100, false, 50, &priority);
    if (st != ST_OK) {
        return st;
    }
    st = dom_build(id, origin, dest, mode, distance, budget, priority, &route);
    if (st != ST_OK) {
        return st;
    }
    if (reg_has(&engine->reg, id)) {
        return ST_DUPLICATE;
    }
    st = jrn_push(&engine->journal, &engine->reg);
    if (st != ST_OK) {
        return st;
    }
    st = reg_add(&engine->reg, &route);
    if (st != ST_OK) {
        return st;
    }
    dom_describe(&route, buf, sizeof buf);
    snprintf(line, sizeof line, "OK ROUTE %s", buf);
    return lines_push(out, line);
}

StatusCode ops_update(Engine *engine, const Fields *fields, Lines *out) {
    char id[MAX_ID + 1];
    char origin[MAX_CODE + 1];
    char dest[MAX_CODE + 1];
    char buf[256];
    char line[320];
    Mode mode;
    int64_t distance;
    int64_t budget;
    int64_t priority;
    Route current;
    Route candidate;
    Route *slot;
    StatusCode st;
    st = lex_allow_only(fields, UPDATE_KEYS, 7);
    if (st != ST_OK) {
        return st;
    }
    st = lex_id(fields, "id", id, sizeof id);
    if (st != ST_OK) {
        return st;
    }
    slot = reg_get(&engine->reg, id);
    if (slot == NULL) {
        return ST_NOT_FOUND;
    }
    current = *slot;
    if (fields->count == 1) {
        return ST_BAD_ARG;
    }
    strcpy(origin, current.origin);
    strcpy(dest, current.dest);
    mode = current.mode;
    distance = current.distance;
    budget = current.budget;
    priority = current.priority;
    st = lex_optional_code(fields, "from", origin, NULL);
    if (st != ST_OK) {
        return st;
    }
    st = lex_optional_code(fields, "to", dest, NULL);
    if (st != ST_OK) {
        return st;
    }
    st = lex_optional_mode(fields, "mode", &mode, NULL);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "distance", 0, 20000, false, current.distance, &distance);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "budget", 0, 10000000, false, current.budget, &budget);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "priority", 0, 100, false, current.priority, &priority);
    if (st != ST_OK) {
        return st;
    }
    st = dom_build(id, origin, dest, mode, distance, budget, priority, &candidate);
    if (st != ST_OK) {
        return st;
    }
    st = jrn_push(&engine->journal, &engine->reg);
    if (st != ST_OK) {
        return st;
    }
    st = reg_replace(&engine->reg, &candidate);
    if (st != ST_OK) {
        return st;
    }
    dom_describe(&candidate, buf, sizeof buf);
    snprintf(line, sizeof line, "OK UPDATE %s", buf);
    return lines_push(out, line);
}

StatusCode ops_remove(Engine *engine, const Fields *fields, Lines *out) {
    char id[MAX_ID + 1];
    char line[80];
    StatusCode st;
    st = lex_allow_only(fields, REMOVE_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    st = lex_id(fields, "id", id, sizeof id);
    if (st != ST_OK) {
        return st;
    }
    if (reg_get(&engine->reg, id) == NULL) {
        return ST_NOT_FOUND;
    }
    st = jrn_push(&engine->journal, &engine->reg);
    if (st != ST_OK) {
        return st;
    }
    st = reg_remove(&engine->reg, id);
    if (st != ST_OK) {
        return st;
    }
    snprintf(line, sizeof line, "OK REMOVE id=%s", id);
    return lines_push(out, line);
}

StatusCode ops_rollback(Engine *engine, const Fields *fields, Lines *out) {
    static const char *KEYS[] = {"steps"};
    char line[96];
    int64_t steps;
    size_t undone = 0;
    StatusCode st;
    st = lex_allow_only(fields, KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "steps", 1, HISTORY_CAP, false, 1, &steps);
    if (st != ST_OK) {
        return st;
    }
    st = jrn_restore(&engine->journal, &engine->reg, (size_t)steps, &undone);
    if (st != ST_OK) {
        return st;
    }
    snprintf(line, sizeof line, "OK ROLLBACK steps=%zu restored=%d", undone,
             reg_count(&engine->reg));
    return lines_push(out, line);
}
