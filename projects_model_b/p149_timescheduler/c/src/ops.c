#include "common.h"

static StatusCode ops_checkpoint(Registry *registry, Journal *journal) {
    return jrn_remember(journal, registry);
}

StatusCode ops_register(Registry *registry, Journal *journal, const Task *task) {
    StatusCode status = ST_OK;
    if (reg_find(registry, task->id) != NULL) {
        return ST_DUPLICATE;
    }
    status = ops_checkpoint(registry, journal);
    if (status != ST_OK) {
        return status;
    }
    return reg_add(registry, task);
}

StatusCode ops_update_text(Registry *registry, Journal *journal, const char *task_id,
                           const char *field, const char *value) {
    Task *task = reg_find(registry, task_id);
    Task replacement;
    StatusCode status = ST_OK;
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    replacement = *task;
    if (strcmp(field, "title") == 0) {
        snprintf(replacement.title, ID_CAP, "%s", value);
    } else if (strcmp(field, "status") == 0) {
        replacement.status = dom_status_from(value);
    } else {
        return ST_FIELD;
    }
    status = ops_checkpoint(registry, journal);
    if (status != ST_OK) {
        return status;
    }
    return reg_put(registry, &replacement);
}

StatusCode ops_update_number(Registry *registry, Journal *journal, const char *task_id,
                             const char *field, int64_t value) {
    Task *task = reg_find(registry, task_id);
    Task replacement;
    StatusCode status = ST_OK;
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    replacement = *task;
    if (strcmp(field, "priority") == 0) {
        replacement.priority = value;
    } else if (strcmp(field, "duration") == 0) {
        replacement.duration = value;
        if (dom_scheduled(&replacement) && reg_has_conflict(registry, &replacement)) {
            return ST_CONFLICT;
        }
    } else {
        return ST_FIELD;
    }
    status = ops_checkpoint(registry, journal);
    if (status != ST_OK) {
        return status;
    }
    return reg_put(registry, &replacement);
}

StatusCode ops_schedule(Registry *registry, Journal *journal, const char *task_id, int64_t start) {
    Task *task = reg_find(registry, task_id);
    Task candidate;
    StatusCode status = ST_OK;
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    if (task->status == STATUS_DONE || dom_scheduled(task)) {
        return ST_STATE;
    }
    candidate = *task;
    candidate.start = start;
    if (candidate.start + candidate.duration > DAY_MINUTES) {
        return ST_RANGE;
    }
    if (reg_has_conflict(registry, &candidate)) {
        return ST_CONFLICT;
    }
    status = ops_checkpoint(registry, journal);
    if (status != ST_OK) {
        return status;
    }
    return reg_put(registry, &candidate);
}

StatusCode ops_remove(Registry *registry, Journal *journal, const char *task_id) {
    StatusCode status = ST_OK;
    if (reg_find(registry, task_id) == NULL) {
        return ST_NOT_FOUND;
    }
    status = ops_checkpoint(registry, journal);
    if (status != ST_OK) {
        return status;
    }
    reg_remove(registry, task_id);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, int64_t count) {
    if (count < 1 || count > 100) {
        return ST_RANGE;
    }
    if ((size_t)count > jrn_available(journal)) {
        return ST_NO_HISTORY;
    }
    return jrn_rollback(journal, registry, count);
}
