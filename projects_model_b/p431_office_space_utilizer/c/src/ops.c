#include "common.h"

static bool known_field(const char *key) {
    return strcmp(key, "zone") == 0 || strcmp(key, "seats") == 0 ||
           strcmp(key, "occupied") == 0;
}

void ops_init(OperationEngine *engine, Registry *reg, JournalLog *journal) {
    engine->reg = reg;
    engine->journal = journal;
}

StatusCode ops_register(OperationEngine *engine, const char *wid, const char *zone,
                        const char *seats_token, const char *occupied_token,
                        Workspace *out) {
    if (lex_valid_identifier(wid) != ST_OK || lex_valid_identifier(zone) != ST_OK) {
        return ST_BAD_ID;
    }
    int64_t seats64 = 0;
    if (lex_parse_int(seats_token, 1, 1000, &seats64) != ST_OK) {
        return ST_BAD_INT;
    }
    int seats = (int)seats64;
    int64_t occupied64 = 0;
    if (lex_parse_int(occupied_token, 0, seats64, &occupied64) != ST_OK) {
        return ST_BAD_INT;
    }
    Workspace workspace;
    if (dom_create(wid, zone, seats, (int)occupied64, &workspace) != ST_OK) {
        return ST_BAD_INT;
    }
    StatusCode status = reg_add(engine->reg, &workspace);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(engine->journal, wid, NULL, "REGISTER");
    if (status != ST_OK) {
        (void)reg_remove(engine->reg, wid, &workspace);
        return status;
    }
    *out = workspace;
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const char *wid,
                      const KeyValue *fields, int field_count, Workspace *out) {
    for (int index = 0; index < field_count; index++) {
        if (!known_field(fields[index].key)) {
            return ST_BAD_FIELD;
        }
    }
    Workspace old;
    StatusCode status = reg_get(engine->reg, wid, &old);
    if (status != ST_OK) {
        return status;
    }
    Workspace updated = old;
    int64_t occupied_value = (int64_t)old.occupied;
    for (int index = 0; index < field_count; index++) {
        const char *key = fields[index].key;
        const char *value = fields[index].value;
        if (strcmp(key, "zone") == 0) {
            if (lex_valid_identifier(value) != ST_OK) {
                return ST_BAD_ID;
            }
            snprintf(updated.zone, sizeof(updated.zone), "%s", value);
        } else if (strcmp(key, "seats") == 0) {
            int64_t parsed = 0;
            if (lex_parse_int(value, INT64_MIN, INT64_MAX, &parsed) != ST_OK) {
                return ST_BAD_INT;
            }
            int seats = 0;
            if (dom_checked_seats(parsed, &seats) != ST_OK) {
                return ST_BAD_INT;
            }
            updated.seats = seats;
        } else {
            if (lex_parse_int(value, INT64_MIN, INT64_MAX, &occupied_value) != ST_OK) {
                return ST_BAD_INT;
            }
        }
    }
    if (dom_checked_occupied(occupied_value, updated.seats, &updated.occupied) != ST_OK) {
        return ST_BAD_INT;
    }
    status = reg_replace(engine->reg, &updated);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(engine->journal, wid, &old, "UPDATE");
    if (status != ST_OK) {
        (void)reg_replace(engine->reg, &old);
        return status;
    }
    *out = updated;
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const char *wid, Workspace *out) {
    Workspace old;
    StatusCode status = reg_get(engine->reg, wid, &old);
    if (status != ST_OK) {
        return status;
    }
    status = reg_remove(engine->reg, wid, &old);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(engine->journal, wid, &old, "REMOVE");
    if (status != ST_OK) {
        (void)reg_add(engine->reg, &old);
        return status;
    }
    *out = old;
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, int steps, int *done) {
    if (steps < 1 || steps > jrn_remaining(engine->journal)) {
        return ST_ROLLBACK_RANGE;
    }
    for (int index = 0; index < steps; index++) {
        JournalEntry entry;
        StatusCode status = jrn_pop(engine->journal, &entry);
        if (status != ST_OK) {
            return status;
        }
        Workspace removed;
        if (!entry.has_before) {
            status = reg_remove(engine->reg, entry.wid, &removed);
        } else if (reg_contains(engine->reg, entry.wid)) {
            status = reg_replace(engine->reg, &entry.before);
        } else {
            status = reg_add(engine->reg, &entry.before);
        }
        if (status != ST_OK) {
            return status;
        }
    }
    *done = steps;
    return ST_OK;
}
