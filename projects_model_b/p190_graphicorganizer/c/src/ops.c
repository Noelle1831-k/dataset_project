#include "common.h"

static const char *const ADD_FIELDS[] = {
    "id", "kind", "x", "y", "w", "h", "layer", "style", "label", NULL
};
static const char *const CORE_FIELDS[] = {
    "id", "kind", "x", "y", "w", "h", "layer", "style", NULL
};
static const char *const UPDATE_FIELDS[] = {"id", NULL};
static const char *const GRID_FIELDS[] = {"cols", "rows", "cell", "gap", NULL};

void ops_init(Engine *engine) {
    reg_init(&engine->reg);
    jrn_init(&engine->journal);
    engine->grid = (Grid){ 8, 6, 100, 0 };
}

void ops_destroy(Engine *engine) {
    reg_destroy(&engine->reg);
    jrn_destroy(&engine->journal);
}

StatusCode ops_add(Engine *engine, const FieldMap *fields, char id_out[17]) {
    StatusCode status = lex_fields_require(fields, ADD_FIELDS, CORE_FIELDS);
    if (status != ST_OK) return status;
    Element entry;
    status = dom_build(fields, &entry);
    if (status != ST_OK) return status;
    if (reg_has(&engine->reg, entry.id)) return ST_DUP;
    status = jrn_record(&engine->journal, &engine->reg);
    if (status != ST_OK) return status;
    status = reg_add(&engine->reg, &entry);
    if (status != ST_OK) return status;
    strcpy(id_out, entry.id);
    return ST_OK;
}

StatusCode ops_update(Engine *engine, const FieldMap *fields, char id_out[17]) {
    StatusCode status = lex_fields_require(fields, ADD_FIELDS, UPDATE_FIELDS);
    if (status != ST_OK) return status;
    const char *id = lex_fields_get(fields, "id");
    const Element *entry = reg_get(&engine->reg, id);
    if (!entry) return ST_NOT_FOUND;
    Element candidate;
    status = dom_update(entry, fields, &candidate);
    if (status != ST_OK) return status;
    status = jrn_record(&engine->journal, &engine->reg);
    if (status != ST_OK) return status;
    status = reg_replace(&engine->reg, &candidate);
    if (status != ST_OK) return status;
    strcpy(id_out, candidate.id);
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const FieldMap *fields, char id_out[17]) {
    static const char *const REMOVE_FIELDS[] = {"id", NULL};
    StatusCode status = lex_fields_require(fields, REMOVE_FIELDS, REMOVE_FIELDS);
    if (status != ST_OK) return status;
    const char *id = lex_fields_get(fields, "id");
    if (!reg_get(&engine->reg, id)) return ST_NOT_FOUND;
    status = jrn_record(&engine->journal, &engine->reg);
    if (status != ST_OK) return status;
    status = reg_remove(&engine->reg, id);
    if (status != ST_OK) return status;
    strcpy(id_out, id);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const FieldMap *fields, int64_t *applied,
                        int64_t *depth) {
    int64_t steps = 0;
    StatusCode status = jrn_parse_steps(fields, &steps);
    if (status != ST_OK) return status;
    return jrn_rollback(&engine->journal, &engine->reg, steps, applied, depth);
}

StatusCode ops_set_grid(Engine *engine, const FieldMap *fields, Grid *out) {
    StatusCode status = lex_fields_require(fields, GRID_FIELDS, GRID_FIELDS);
    if (status != ST_OK) return status;
    Grid grid;
    status = dom_grid(fields, &grid);
    if (status != ST_OK) return status;
    engine->grid = grid;
    *out = grid;
    return ST_OK;
}
