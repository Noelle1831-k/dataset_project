#include "common.h"

static const char *const INIT_ALLOWED[] = {"budget"};
static const char *const INIT_REQUIRED[] = {"budget"};
static const char *const ADD_ALLOWED[] = {
    "id", "name", "duration", "priority", "deadline"
};
static const char *const ADD_REQUIRED[] = {"id", "duration", "priority"};
static const char *const PROGRESS_ALLOWED[] = {"id", "delta"};
static const char *const PROGRESS_REQUIRED[] = {"id", "delta"};
static const char *const REMOVE_ALLOWED[] = {"id"};
static const char *const REMOVE_REQUIRED[] = {"id"};
static const char *const ROLLBACK_ALLOWED[] = {"steps"};
static const char *const ROLLBACK_REQUIRED[] = {"steps"};

static FaultCode decode(const char *text, int64_t *value) {
    return lex_decode_i64(text, value) == ST_OK ? FC_NONE : FC_ARG;
}

FaultCode ops_init(Registry *registry, Journal *journal, const Command *command,
                   char *out, size_t cap) {
    int64_t budget = 0;
    FaultCode fault = lex_require_keys(command, INIT_ALLOWED, 1,
                                       INIT_REQUIRED, 1);
    if (fault != FC_NONE) {
        return fault;
    }
    fault = decode(lex_get_value(command, "budget", ""), &budget);
    if (fault != FC_NONE) {
        return fault;
    }
    if (budget < 1 || budget > 10000) {
        return FC_ARG;
    }
    reg_reset(registry, budget);
    jrn_clear(journal);
    snprintf(out, cap, "OK INIT budget=%" PRId64, budget);
    return FC_NONE;
}

FaultCode ops_add(Registry *registry, Journal *journal, const Command *command,
                  char *out, size_t cap) {
    const char *tid;
    const char *name;
    int64_t duration;
    int64_t priority;
    int64_t deadline;
    int64_t planned;
    Task task;
    FaultCode fault = lex_require_keys(command, ADD_ALLOWED, 5,
                                       ADD_REQUIRED, 3);
    if (fault != FC_NONE) {
        return fault;
    }
    if (!registry->initialized) {
        return FC_INIT;
    }
    tid = lex_get_value(command, "id", "");
    name = lex_get_value(command, "name", "task");
    fault = decode(lex_get_value(command, "duration", ""), &duration);
    if (fault != FC_NONE) {
        return fault;
    }
    fault = decode(lex_get_value(command, "priority", ""), &priority);
    if (fault != FC_NONE) {
        return fault;
    }
    fault = decode(lex_get_value(command, "deadline", "0"), &deadline);
    if (fault != FC_NONE) {
        return fault;
    }
    if (reg_find(registry, tid) != NULL) {
        return FC_DUP;
    }
    if (registry->count >= MAX_TASKS) {
        return FC_FULL;
    }
    {
        Totals totals;
        reg_totals(registry, &totals);
        planned = totals.planned;
    }
    if (planned + duration > registry->budget) {
        return FC_CAPACITY;
    }
    fault = dom_task_init(&task, tid, name, duration, priority, deadline,
                          registry->seq);
    if (fault != FC_NONE) {
        return fault;
    }
    ++registry->seq;
    reg_add(registry, &task);
    jrn_record_add(journal, tid);
    snprintf(out, cap, "OK ADD id=%s", tid);
    return FC_NONE;
}

FaultCode ops_progress(Registry *registry, Journal *journal,
                       const Command *command, char *out, size_t cap) {
    Task *task;
    int64_t delta;
    int64_t previous;
    Totals totals;
    FaultCode fault = lex_require_keys(command, PROGRESS_ALLOWED, 2,
                                       PROGRESS_REQUIRED, 2);
    if (fault != FC_NONE) {
        return fault;
    }
    if (!registry->initialized) {
        return FC_INIT;
    }
    task = reg_find(registry, lex_get_value(command, "id", ""));
    if (task == NULL) {
        return FC_NOT_FOUND;
    }
    fault = decode(lex_get_value(command, "delta", ""), &delta);
    if (fault != FC_NONE) {
        return fault;
    }
    if (delta < 1 || delta > 600) {
        return FC_ARG;
    }
    if (strcmp(dom_status(task), TASK_DONE) == 0) {
        return FC_DONE;
    }
    reg_totals(registry, &totals);
    if (totals.used + delta > registry->budget) {
        return FC_CAPACITY;
    }
    previous = task->progress;
    task->progress += delta;
    jrn_record_progress(journal, task->tid, previous);
    snprintf(out, cap, "OK PROGRESS id=%s progress=%" PRId64 " status=%s",
             task->tid, task->progress, dom_status(task));
    return FC_NONE;
}

FaultCode ops_remove(Registry *registry, Journal *journal,
                     const Command *command, char *out, size_t cap) {
    Task *task;
    Task snapshot;
    int index;
    FaultCode fault = lex_require_keys(command, REMOVE_ALLOWED, 1,
                                       REMOVE_REQUIRED, 1);
    if (fault != FC_NONE) {
        return fault;
    }
    if (!registry->initialized) {
        return FC_INIT;
    }
    task = reg_find(registry, lex_get_value(command, "id", ""));
    if (task == NULL) {
        return FC_NOT_FOUND;
    }
    if (strcmp(dom_status(task), TASK_PENDING) != 0) {
        return FC_STATE;
    }
    dom_copy(&snapshot, task);
    index = reg_remove(registry, task);
    jrn_record_remove(journal, &snapshot, index);
    snprintf(out, cap, "OK REMOVE id=%s", snapshot.tid);
    return FC_NONE;
}

FaultCode ops_rollback(Registry *registry, Journal *journal,
                       const Command *command, char *out, size_t cap) {
    int64_t steps;
    FaultCode fault = lex_require_keys(command, ROLLBACK_ALLOWED, 1,
                                       ROLLBACK_REQUIRED, 1);
    if (fault != FC_NONE) {
        return fault;
    }
    if (!registry->initialized) {
        return FC_INIT;
    }
    fault = decode(lex_get_value(command, "steps", ""), &steps);
    if (fault != FC_NONE) {
        return fault;
    }
    if (steps < 1 || steps > 200) {
        return FC_ARG;
    }
    if (steps > journal->length) {
        return FC_RANGE;
    }
    jrn_rollback(registry, journal, steps);
    snprintf(out, cap, "OK ROLLBACK steps=%" PRId64, steps);
    return FC_NONE;
}
