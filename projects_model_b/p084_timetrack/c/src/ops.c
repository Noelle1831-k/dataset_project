#include "common.h"

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

StatusCode ops_add(OperationEngine *engine, const char *ident, const char *category,
                   int64_t minutes, char *output, size_t capacity) {
    if (reg_find(engine->registry, ident) != NULL) {
        return ST_EXISTS;
    }
    if (reg_count(engine->registry) >= TT_MAX_ACTIVE) {
        return ST_LIMIT;
    }
    StatusCode status = jrn_record(engine->journal, engine->registry);
    if (status != ST_OK) {
        return status;
    }
    Activity activity = dom_make_activity(ident, category, minutes);
    status = reg_insert(engine->registry, &activity);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, capacity, "OK ADD %s %s %" PRId64, ident, category, minutes);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const char *ident, int64_t minutes,
                      char *output, size_t capacity) {
    const Activity *found = reg_find(engine->registry, ident);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t old_minutes = found->minutes;
    StatusCode status = jrn_record(engine->journal, engine->registry);
    if (status != ST_OK) {
        return status;
    }
    Activity updated;
    status = reg_replace(engine->registry, ident, minutes, &updated);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, capacity, "OK UPDATE %s %" PRId64 " %" PRId64,
             ident, old_minutes, updated.minutes);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const char *ident,
                      char *output, size_t capacity) {
    const Activity *found = reg_find(engine->registry, ident);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    StatusCode status = jrn_record(engine->journal, engine->registry);
    if (status != ST_OK) {
        return status;
    }
    Activity removed;
    status = reg_remove(engine->registry, ident, &removed);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, capacity, "OK REMOVE %s %" PRId64, ident, removed.minutes);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, size_t steps,
                        char *output, size_t capacity) {
    if (steps > TT_MAX_ROLLBACK) {
        return ST_RANGE;
    }
    size_t applied = jrn_rollback(engine->journal, engine->registry, steps);
    snprintf(output, capacity, "OK ROLLBACK %zu %zu",
             applied, jrn_depth(engine->journal));
    return ST_OK;
}
