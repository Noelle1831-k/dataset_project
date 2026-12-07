#include "common.h"

static OpResult ops_error(const char *code) {
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.ok = false;
    snprintf(result.code, ERR_CODE_LEN, "%s", code);
    return result;
}

static OpResult ops_success(const char *id, int64_t version) {
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.ok = true;
    if (id != NULL) {
        snprintf(result.id, sizeof(result.id), "%s", id);
    }
    result.version = version;
    return result;
}

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

OpResult ops_register(OperationEngine *engine, const char *id, const char *name,
                      int64_t target, int64_t priority, int64_t days_mask) {
    Routine routine;
    if (reg_contains(engine->registry, id)) {
        return ops_error("DUPLICATE_ID");
    }
    if (dom_build_routine(id, name, target, priority, days_mask, &routine) != ST_OK) {
        return ops_error("BAD_VALUE");
    }
    jrn_record(engine->journal, engine->registry);
    reg_add(engine->registry, &routine);
    return ops_success(id, reg_bump_version(engine->registry));
}

OpResult ops_log(OperationEngine *engine, const char *id, int64_t slot,
                 int64_t minutes) {
    Routine *routine = reg_find(engine->registry, id);
    if (routine == NULL) {
        return ops_error("NOT_FOUND");
    }
    jrn_record(engine->journal, engine->registry);
    routine->logs[slot] = minutes;
    return ops_success(id, reg_bump_version(engine->registry));
}

OpResult ops_update(OperationEngine *engine, const char *id, bool has_target,
                    int64_t target, bool has_priority, int64_t priority,
                    bool has_days, int64_t days_mask) {
    Routine *routine = reg_find(engine->registry, id);
    if (routine == NULL) {
        return ops_error("NOT_FOUND");
    }
    if (!has_target && !has_priority && !has_days) {
        return ops_error("MISSING_ARG");
    }
    jrn_record(engine->journal, engine->registry);
    if (has_target) {
        routine->target = target;
    }
    if (has_priority) {
        routine->priority = priority;
    }
    if (has_days) {
        routine->days_mask = days_mask;
    }
    return ops_success(id, reg_bump_version(engine->registry));
}

OpResult ops_remove(OperationEngine *engine, const char *id) {
    if (!reg_contains(engine->registry, id)) {
        return ops_error("NOT_FOUND");
    }
    jrn_record(engine->journal, engine->registry);
    reg_remove(engine->registry, id);
    return ops_success(id, reg_bump_version(engine->registry));
}

OpResult ops_rollback(OperationEngine *engine) {
    int64_t version = 0;
    if (!jrn_rollback(engine->journal, engine->registry, &version)) {
        return ops_error("EMPTY_JOURNAL");
    }
    return ops_success(NULL, version);
}
