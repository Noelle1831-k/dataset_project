#include "common.h"

void ops_init(OperationEngine *engine, Registry *reg, Journal *jrn) {
    engine->reg = reg;
    engine->jrn = jrn;
}

StatusCode ops_add(OperationEngine *engine, const char *id, const char *title,
                   const char *tag, int64_t score) {
    if (reg_has(engine->reg, id)) {
        return ST_EXISTS;
    }
    if (jrn_record(engine->jrn, engine->reg) != ST_OK) {
        return ST_BAD_ARG;
    }
    Note note;
    dom_note_init(&note, id, title, tag, score);
    StatusCode status = reg_add(engine->reg, &note);
    dom_note_free(&note);
    return status;
}

StatusCode ops_link(OperationEngine *engine, const char *source,
                    const char *target) {
    if (strcmp(source, target) == 0) {
        return ST_BAD_ARG;
    }
    if (!reg_has(engine->reg, source) || !reg_has(engine->reg, target)) {
        return ST_NOT_FOUND;
    }
    if (dom_has_link(reg_find(engine->reg, source), target)) {
        return ST_EXISTS;
    }
    if (jrn_record(engine->jrn, engine->reg) != ST_OK) {
        return ST_BAD_ARG;
    }
    return dom_link_notes(engine->reg, source, target);
}

StatusCode ops_update(OperationEngine *engine, const char *id,
                      const char *tag, int64_t score) {
    Note *note = reg_find(engine->reg, id);
    if (note == NULL) {
        return ST_NOT_FOUND;
    }
    if (jrn_record(engine->jrn, engine->reg) != ST_OK) {
        return ST_BAD_ARG;
    }
    snprintf(note->tag, sizeof(note->tag), "%s", tag);
    note->score = score;
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const char *id) {
    if (!reg_has(engine->reg, id)) {
        return ST_NOT_FOUND;
    }
    if (jrn_record(engine->jrn, engine->reg) != ST_OK) {
        return ST_BAD_ARG;
    }
    dom_unlink_all(engine->reg, id);
    reg_remove(engine->reg, id);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, size_t steps) {
    return jrn_rollback(engine->jrn, steps, engine->reg);
}
