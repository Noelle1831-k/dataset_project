#include "common.h"

StatusCode ops_register(OpsEngine *engine, const char *id, const char *title,
                        int priority, int64_t estimate, char *out, size_t size) {
    Snapshot image;
    Task task;
    reg_snapshot(engine->registry, &image);
    dom_init(&task, id, title, priority, estimate);
    if (!reg_add(engine->registry, &task)) return ST_EXISTS;
    if (!jrn_record(engine->journal, &image, "REGISTER")) return ST_RANGE;
    snprintf(out, size, "OK REGISTER id=%s status=%s progress_bps=%" PRId64
             " remaining=%" PRId64, id, dom_status(&task), dom_progress(&task),
             dom_remaining(&task));
    return ST_OK;
}

StatusCode ops_update(OpsEngine *engine, const char *id, int priority, int64_t estimate,
                      char *out, size_t size) {
    Task *task = reg_get(engine->registry, id);
    Snapshot image;
    if (task == NULL) return ST_NOT_FOUND;
    reg_snapshot(engine->registry, &image);
    task->priority = priority;
    task->estimate = estimate;
    if (!jrn_record(engine->journal, &image, "UPDATE")) return ST_RANGE;
    snprintf(out, size, "OK UPDATE id=%s priority=%d estimate=%" PRId64
             " progress_bps=%" PRId64 " status=%s", id, priority, estimate,
             dom_progress(task), dom_status(task));
    return ST_OK;
}

StatusCode ops_progress(OpsEngine *engine, const char *id, int64_t minutes,
                        char *out, size_t size) {
    Task *task = reg_get(engine->registry, id);
    Snapshot image;
    if (task == NULL) return ST_NOT_FOUND;
    reg_snapshot(engine->registry, &image);
    task->spent += minutes;
    if (!jrn_record(engine->journal, &image, "PROGRESS")) return ST_RANGE;
    snprintf(out, size, "OK PROGRESS id=%s status=%s progress_bps=%" PRId64
             " remaining=%" PRId64, id, dom_status(task), dom_progress(task),
             dom_remaining(task));
    return ST_OK;
}

StatusCode ops_remove(OpsEngine *engine, const char *id, char *out, size_t size) {
    Snapshot image;
    if (reg_get(engine->registry, id) == NULL) return ST_NOT_FOUND;
    reg_snapshot(engine->registry, &image);
    reg_remove(engine->registry, id);
    if (!jrn_record(engine->journal, &image, "REMOVE")) return ST_RANGE;
    snprintf(out, size, "OK REMOVE id=%s", id);
    return ST_OK;
}

StatusCode ops_rollback(OpsEngine *engine, int amount, char *out, size_t size) {
    int remaining = 0;
    StatusCode status = jrn_rollback(engine->journal, engine->registry, amount, &remaining);
    if (status != ST_OK) return status;
    snprintf(out, size, "OK ROLLBACK n=%d remaining_history=%d", amount, remaining);
    return ST_OK;
}
