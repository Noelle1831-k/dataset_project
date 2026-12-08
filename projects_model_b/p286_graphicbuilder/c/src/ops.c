#include "common.h"

void ops_engine_init(OperationEngine *engine)
{
    memset(engine, 0, sizeof(*engine));
}

StatusCode ops_define(OperationEngine *engine, int64_t id, const char *kind,
                      int64_t width, int64_t height, int64_t fill)
{
    Shape shape;
    StatusCode status = dom_build_shape(id, kind, width, height, fill, &shape);
    if (status != ST_OK) { return status; }
    if (reg_find(&engine->repo, id) != NULL) { return ST_DUPLICATE; }
    jrn_record(&engine->journal, &engine->repo);
    status = reg_add(&engine->repo, &shape);
    if (status != ST_OK) { jrn_discard_last(&engine->journal); }
    return status;
}

StatusCode ops_update(OperationEngine *engine, int64_t id, const char *field,
                      int64_t value)
{
    Shape *shape = reg_find(&engine->repo, id);
    if (shape == NULL) { return ST_NOT_FOUND; }
    if (!dom_valid_field(field) || !dom_valid_value(field, value)) {
        return ST_BAD_ARG;
    }
    jrn_record(&engine->journal, &engine->repo);
    if (strcmp(field, "w") == 0) { shape->width = value; }
    else if (strcmp(field, "h") == 0) { shape->height = value; }
    else { shape->fill = value; }
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, int64_t id)
{
    StatusCode status;
    if (reg_find(&engine->repo, id) == NULL) { return ST_NOT_FOUND; }
    jrn_record(&engine->journal, &engine->repo);
    status = reg_remove(&engine->repo, id);
    return status;
}

StatusCode ops_rollback(OperationEngine *engine, int steps)
{
    if (steps < 1 || steps > 8) { return ST_BAD_ARG; }
    if (!jrn_undo(&engine->journal, &engine->repo, steps)) { return ST_EMPTY; }
    return ST_OK;
}
