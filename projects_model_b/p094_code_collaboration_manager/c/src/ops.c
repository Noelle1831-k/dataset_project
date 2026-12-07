#include "common.h"

const Workspace *ops_lookup(Engine *engine, const char *id, StatusCode *status)
{
    Workspace *found = reg_find(&engine->reg, id);
    if (found == NULL) {
        *status = ST_NOT_FOUND;
        return NULL;
    }
    *status = ST_OK;
    return found;
}

StatusCode ops_create(Engine *engine, const char *id, const char *owner, int64_t lines,
                      int64_t priority, Workspace *out)
{
    if (reg_has(&engine->reg, id)) {
        return ST_DUP;
    }
    StatusCode status = dom_build(id, owner, lines, priority, out);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&engine->jrn, "CREATE", id, NULL);
    return reg_add(&engine->reg, out);
}

StatusCode ops_review(Engine *engine, const char *id, int64_t amount, Workspace *out)
{
    StatusCode status = ST_OK;
    const Workspace *current = ops_lookup(engine, id, &status);
    if (current == NULL) {
        return status;
    }
    status = dom_apply_review(current, amount, out);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&engine->jrn, "REVIEW", id, current);
    reg_put(&engine->reg, out);
    return ST_OK;
}

StatusCode ops_conflict(Engine *engine, const char *id, int64_t delta, Workspace *out)
{
    StatusCode status = ST_OK;
    const Workspace *current = ops_lookup(engine, id, &status);
    if (current == NULL) {
        return status;
    }
    status = dom_apply_conflict(current, delta, out);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&engine->jrn, "CONFLICT", id, current);
    reg_put(&engine->reg, out);
    return ST_OK;
}

StatusCode ops_merge(Engine *engine, const char *id, Workspace *out)
{
    StatusCode status = ST_OK;
    const Workspace *current = ops_lookup(engine, id, &status);
    if (current == NULL) {
        return status;
    }
    if (strcmp(current->status, "MERGED") == 0) {
        return ST_BAD_STATUS;
    }
    if (current->lines == 0) {
        return ST_EMPTY;
    }
    if (!dom_mergeable(current)) {
        return ST_POLICY;
    }
    *out = *current;
    memcpy(out->status, "MERGED", 7);
    out->rev = current->rev + 1;
    jrn_record(&engine->jrn, "MERGE", id, current);
    reg_put(&engine->reg, out);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, int64_t steps, int64_t *restored)
{
    if (steps < 1 || steps > (int64_t)jrn_size(&engine->jrn)) {
        return ST_RANGE;
    }
    *restored = 0;
    for (int64_t index = 0; index < steps; index++) {
        JournalEntry entry;
        if (!jrn_pop(&engine->jrn, &entry)) {
            break;
        }
        if (!entry.has_prev) {
            reg_remove(&engine->reg, entry.eid);
        } else {
            reg_put(&engine->reg, &entry.prev);
        }
        (*restored)++;
    }
    return ST_OK;
}
