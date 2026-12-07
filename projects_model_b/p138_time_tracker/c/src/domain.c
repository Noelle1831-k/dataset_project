#include "common.h"

void dom_init_task(Task *task, const char *id, const char *name,
                   const char *category, int64_t budget, int64_t alert_at) {
    memset(task, 0, sizeof(*task));
    snprintf(task->id, sizeof(task->id), "%s", id);
    snprintf(task->name, sizeof(task->name), "%s", name);
    snprintf(task->category, sizeof(task->category), "%s", category);
    task->budget = budget;
    task->alert_at = alert_at;
    task->actual = 0;
    task->sessions = 0;
    task->running = false;
    task->started = -1;
}

bool dom_valid_registration(const char *id, const char *name,
                            const char *category, int64_t budget,
                            int64_t alert_at) {
    if (!lex_valid_id(id) || !lex_valid_name(name) ||
        !lex_valid_category(category)) {
        return false;
    }
    if (budget < 1 || budget > MAX_BUDGET) {
        return false;
    }
    return alert_at >= 0 && alert_at <= budget;
}

bool dom_is_alert(const Task *task) {
    return task->actual >= task->alert_at;
}

const char *dom_status(const Task *task) {
    if (task->running) {
        return "RUNNING";
    }
    if (dom_is_alert(task)) {
        return "ALERT";
    }
    return "READY";
}
