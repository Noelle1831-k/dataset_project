#include "common.h"

void ops_attach(Engine *engine, Registry *reg, JournalLog *log) {
    engine->reg = reg;
    engine->jrn = log;
}

StatusCode ops_register(Engine *engine, int64_t id, const char *name, const char *route, int64_t dist,
                        int64_t mins, int64_t budget, Trip *out, char *err) {
    StatusCode status;
    if (reg_get(engine->reg, id) != NULL) {
        lex_copy(err, ERR_CAP, "DUP_ID");
        return ST_BAD_ARG;
    }
    status = dom_build(id, name, route, dist, mins, budget, "ACTIVE", out, err);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(engine->reg, out);
    if (status != ST_OK) {
        lex_copy(err, ERR_CAP, "CAPACITY");
        return status;
    }
    jrn_record_add(engine->jrn, out);
    return ST_OK;
}

StatusCode ops_update(Engine *engine, int64_t id, const TripPatch *patch, Trip *out, char *err) {
    const Trip *current = reg_get(engine->reg, id);
    Trip before;
    Trip build;
    char target[STATUS_CAP];
    int64_t dist;
    int64_t mins;
    int64_t budget;
    char route[TRIP_TEXT_CAP];
    StatusCode status;
    if (current == NULL) {
        lex_copy(err, ERR_CAP, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (!dom_open(current)) {
        lex_copy(err, ERR_CAP, "CLOSED");
        return ST_BAD_ARG;
    }
    if (!patch->has_dist && !patch->has_mins && !patch->has_budget && !patch->has_route &&
        !patch->has_status) {
        lex_copy(err, ERR_CAP, "NO_FIELDS");
        return ST_BAD_ARG;
    }
    before = *current;
    dist = patch->has_dist ? patch->dist : before.dist;
    mins = patch->has_mins ? patch->mins : before.mins;
    budget = patch->has_budget ? patch->budget : before.budget;
    if (patch->has_route) {
        lex_copy(route, sizeof(route), patch->route);
    } else {
        lex_copy(route, sizeof(route), before.route);
    }
    lex_copy(target, sizeof(target), before.status);
    if (patch->has_status) {
        status = dom_transition(before.status, patch->status, target, sizeof(target), err);
        if (status != ST_OK) {
            return status;
        }
    }
    status = dom_check(dist, mins, budget, err);
    if (status != ST_OK) {
        return status;
    }
    status = dom_build(id, before.name, route, dist, mins, budget, target, &build, err);
    if (status != ST_OK) {
        return status;
    }
    reg_replace(engine->reg, &build);
    jrn_record_patch(engine->jrn, &before, &build);
    *out = build;
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, int64_t id, Trip *out, char *err) {
    const Trip *current = reg_get(engine->reg, id);
    if (current == NULL) {
        lex_copy(err, ERR_CAP, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (!dom_open(current)) {
        lex_copy(err, ERR_CAP, "CLOSED");
        return ST_BAD_ARG;
    }
    if (!reg_drop(engine->reg, id, out)) {
        lex_copy(err, ERR_CAP, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    jrn_record_del(engine->jrn, out);
    return ST_OK;
}

static void ops_invert(Engine *engine, const JournalEntry *entry) {
    Trip evicted;
    if (strcmp(entry->kind, "ADD") == 0) {
        reg_drop(engine->reg, entry->id, &evicted);
        return;
    }
    if (strcmp(entry->kind, "DEL") == 0) {
        if (entry->has_before) {
            reg_add(engine->reg, &entry->before);
        }
        return;
    }
    if (strcmp(entry->kind, "PATCH") == 0 && entry->has_before) {
        reg_replace(engine->reg, &entry->before);
    }
}

int ops_rollback(Engine *engine, int64_t steps) {
    int applied = 0;
    JournalEntry entry;
    while ((int64_t)applied < steps) {
        if (!jrn_pop(engine->jrn, &entry)) {
            break;
        }
        ops_invert(engine, &entry);
        applied += 1;
    }
    return applied;
}

StatusCode ops_touch_score(Engine *engine, int64_t id, Trip *out, char *err) {
    const Trip *current = reg_get(engine->reg, id);
    Trip updated;
    if (current == NULL) {
        lex_copy(err, ERR_CAP, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    updated = *current;
    updated.score = dom_score(updated.dist, updated.mins, updated.budget);
    reg_replace(engine->reg, &updated);
    *out = updated;
    return ST_OK;
}
