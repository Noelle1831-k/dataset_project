#include "common.h"

static const char *const REGISTER_ALLOWED[] = {
    "id", "priority", "effort", "deadline", "category"
};
static const char *const UPDATE_ALLOWED[] = {
    "id", "priority", "effort", "deadline", "category"
};
static const char *const UPDATE_REQUIRED[] = {"id"};
static const char *const REMOVE_ALLOWED[] = {"id"};
static const char *const ROLLBACK_ALLOWED[] = {"steps"};

StatusCode ops_register(OperationEngine *engine, const Args *args, char *out, size_t size) {
    StatusCode status;
    Task task;
    Snapshot snapshot;
    status = lex_require(args, REGISTER_ALLOWED, 5, REGISTER_ALLOWED, 5);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(engine->registry, args_get(args, "id")) != NULL) {
        return ST_CONFLICT;
    }
    status = dom_from_args(args, &task);
    if (status != ST_OK) {
        return status;
    }
    reg_snapshot(engine->registry, &snapshot);
    status = jrn_record(engine->journal, &snapshot);
    if (status != ST_OK) {
        return status;
    }
    status = reg_insert(engine->registry, &task);
    if (status != ST_OK) {
        return status;
    }
    reg_advance(engine->registry);
    snprintf(out, size, "OK REGISTER id=%s score=%" PRId64, task.id, dom_score(&task));
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const Args *args, char *out, size_t size) {
    StatusCode status;
    Task revised;
    Task *found;
    Snapshot snapshot;
    status = lex_require(args, UPDATE_ALLOWED, 5, UPDATE_REQUIRED, 1);
    if (status != ST_OK) {
        return status;
    }
    if (args->count == 1) {
        return ST_ARG;
    }
    found = reg_find(engine->registry, args_get(args, "id"));
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    status = dom_changed_task(found, args, &revised);
    if (status != ST_OK) {
        return status;
    }
    reg_snapshot(engine->registry, &snapshot);
    status = jrn_record(engine->journal, &snapshot);
    if (status != ST_OK) {
        return status;
    }
    reg_replace(engine->registry, &revised);
    reg_advance(engine->registry);
    snprintf(out, size, "OK UPDATE id=%s score=%" PRId64, revised.id, dom_score(&revised));
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const Args *args, char *out, size_t size) {
    StatusCode status;
    Task *found;
    Snapshot snapshot;
    char task_id[SCHED_NAME];
    status = lex_require(args, REMOVE_ALLOWED, 1, REMOVE_ALLOWED, 1);
    if (status != ST_OK) {
        return status;
    }
    found = reg_find(engine->registry, args_get(args, "id"));
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    strcpy(task_id, found->id);
    reg_snapshot(engine->registry, &snapshot);
    status = jrn_record(engine->journal, &snapshot);
    if (status != ST_OK) {
        return status;
    }
    reg_remove(engine->registry, task_id);
    reg_advance(engine->registry);
    snprintf(out, size, "OK REMOVE id=%s", task_id);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Args *args, char *out, size_t size) {
    StatusCode status;
    Snapshot restored;
    int64_t steps = 1;
    bool present = false;
    status = lex_require(args, ROLLBACK_ALLOWED, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(args, "steps", false, &steps, &present);
    if (status != ST_OK) {
        return status;
    }
    if (!present) {
        steps = 1;
    }
    status = jrn_rewind(engine->journal, steps, &restored);
    if (status != ST_OK) {
        return status;
    }
    reg_restore(engine->registry, &restored);
    snprintf(out, size, "OK ROLLBACK steps=%" PRId64 " version=%" PRId64 " count=%d",
             steps, restored.version, restored.count);
    return ST_OK;
}
