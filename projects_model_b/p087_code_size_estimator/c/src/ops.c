#include "common.h"

#include <string.h>

StatusCode ops_register(Registry *reg, Journal *journal,
                        const Module *module, Module *stored) {
    if (reg_count(reg) >= MODULE_CAPACITY) {
        return ST_FULL;
    }
    if (reg_has(reg, module->id)) {
        return ST_EXISTS;
    }
    const Snapshot before = reg_snapshot(reg, module->id);
    jrn_record(journal, module->id, &before);
    if (!reg_add(reg, module)) {
        return ST_FULL;
    }
    *stored = *module;
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const char *id,
                     const char *field, int64_t value, Module *updated) {
    Module *current = reg_get(reg, id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    if (strcmp(field, "loc") != 0 && strcmp(field, "comments") != 0 &&
        strcmp(field, "blanks") != 0 && strcmp(field, "deps") != 0) {
        return ST_BAD_ARG;
    }
    const Snapshot before = reg_snapshot(reg, id);
    jrn_record(journal, id, &before);
    *updated = *current;
    if (strcmp(field, "loc") == 0) {
        updated->loc = value;
    } else if (strcmp(field, "comments") == 0) {
        updated->comments = value;
    } else if (strcmp(field, "blanks") == 0) {
        updated->blanks = value;
    } else {
        updated->deps = value;
    }
    reg_put(reg, updated);
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const char *id,
                     size_t *remaining) {
    if (!reg_has(reg, id)) {
        return ST_NOT_FOUND;
    }
    const Snapshot before = reg_snapshot(reg, id);
    jrn_record(journal, id, &before);
    reg_remove(reg, id);
    *remaining = reg_count(reg);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, size_t steps,
                        size_t *applied, size_t *remaining) {
    if (jrn_depth(journal) == 0) {
        return ST_EMPTY;
    }
    *applied = jrn_rollback(reg, journal, steps);
    *remaining = jrn_depth(journal);
    return ST_OK;
}

const char *ops_code_name(StatusCode status) {
    switch (status) {
    case ST_BAD_ARG:
        return "ARG";
    case ST_NOT_FOUND:
        return "NOTFOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_EXISTS:
        return "EXISTS";
    case ST_FULL:
        return "FULL";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_RANGE:
        return "RANGE";
    case ST_COMMAND:
        return "COMMAND";
    case ST_OK:
        break;
    }
    return "ARG";
}
