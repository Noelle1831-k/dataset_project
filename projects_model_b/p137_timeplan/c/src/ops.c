#include "common.h"

static const char *REG_KEYS[] = {"id", "title", "priority", "est", "deadline"};
static const char *UPD_KEYS[] = {"id", "title", "priority", "est", "deadline"};
static const char *PLAN_KEYS[] = {"id", "start", "len"};
static const char *LOG_KEYS[] = {"id", "minutes"};
static const char *ID_KEYS[] = {"id"};
static const char *N_KEYS[] = {"n"};

StatusCode ops_register(Registry *reg, Journal *journal, const Fields *fields) {
    if (lex_unknown(fields, REG_KEYS, 5) || !lex_require(fields, REG_KEYS, 5)) {
        return ST_BAD_ARG;
    }
    const char *id = lex_get(fields, "id");
    const char *title = lex_get(fields, "title");
    int64_t priority = 0, est = 0, deadline = 0;
    if (!lex_name(id, MAX_ID_LEN) || !lex_name(title, MAX_TITLE_LEN) ||
        !lex_int(lex_get(fields, "priority"), 1, 5, &priority) ||
        !lex_int(lex_get(fields, "est"), 1, 1440, &est) ||
        !lex_int(lex_get(fields, "deadline"), 0, MAX_DAY, &deadline)) {
        return ST_BAD_ARG;
    }
    if (reg_get(reg, id) != NULL) {
        return ST_DUP;
    }
    Task task;
    dom_init_task(&task, id, title, priority, est, deadline);
    jrn_capture(journal, reg);
    reg_add(reg, &task);
    printf("OK REGISTER id=%s priority=%" PRId64 " est=%" PRId64 " deadline=%" PRId64 "\n",
           task.id, task.priority, task.est, task.deadline);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const Fields *fields) {
    if (lex_unknown(fields, UPD_KEYS, 5) || !lex_require(fields, ID_KEYS, 1)) {
        return ST_BAD_ARG;
    }
    Task *task = reg_get(reg, lex_get(fields, "id"));
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    const char *field = NULL;
    int changed = 0;
    for (int index = 1; index < 5; index++) {
        if (lex_has(fields, UPD_KEYS[index])) {
            field = UPD_KEYS[index];
            changed++;
        }
    }
    if (changed != 1) {
        return ST_BAD_ARG;
    }
    int64_t parsed = 0;
    const char *text = NULL;
    int ok = 1;
    if (strcmp(field, "title") == 0) {
        text = lex_get(fields, "title");
        ok = lex_name(text, MAX_TITLE_LEN);
    } else if (strcmp(field, "priority") == 0) {
        ok = lex_int(lex_get(fields, "priority"), 1, 5, &parsed);
    } else if (strcmp(field, "est") == 0) {
        ok = lex_int(lex_get(fields, "est"), 1, 1440, &parsed);
    } else {
        ok = lex_int(lex_get(fields, "deadline"), 0, MAX_DAY, &parsed);
        if (ok && task->length > 0 && task->start + task->length > (parsed + 1) * DAY_MINUTES) {
            ok = 0;
        }
    }
    if (!ok) {
        return ST_BAD_ARG;
    }
    jrn_capture(journal, reg);
    if (strcmp(field, "title") == 0) {
        strcpy(task->title, text);
    } else if (strcmp(field, "priority") == 0) {
        task->priority = parsed;
    } else if (strcmp(field, "est") == 0) {
        task->est = parsed;
    } else {
        task->deadline = parsed;
    }
    if (text != NULL) {
        printf("OK UPDATE id=%s field=%s value=%s\n", task->id, field, text);
    } else {
        printf("OK UPDATE id=%s field=%s value=%" PRId64 "\n", task->id, field, parsed);
    }
    return ST_OK;
}

StatusCode ops_plan(Registry *reg, Journal *journal, const Fields *fields) {
    if (lex_unknown(fields, PLAN_KEYS, 3) || !lex_require(fields, PLAN_KEYS, 3)) {
        return ST_BAD_ARG;
    }
    Task *task = reg_get(reg, lex_get(fields, "id"));
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    if (dom_status(task) == STATUS_DONE) {
        return ST_BAD_ARG;
    }
    int64_t start = 0, length = 0;
    if (!lex_int(lex_get(fields, "start"), 0, MAX_START, &start) ||
        !lex_int(lex_get(fields, "len"), 1, 1440, &length) ||
        length > dom_remaining(task)) {
        return ST_BAD_ARG;
    }
    int64_t end = start + length;
    if (end > dom_deadline_limit(task) || end > MAX_START) {
        return ST_BAD_ARG;
    }
    if (reg_find_conflict(reg, task->id, start, end) != NULL) {
        return ST_CONFLICT;
    }
    jrn_capture(journal, reg);
    task->start = start;
    task->length = length;
    printf("OK PLAN id=%s start=%" PRId64 " end=%" PRId64 " remaining=%" PRId64 "\n",
           task->id, start, end, dom_remaining(task));
    return ST_OK;
}

StatusCode ops_log(Registry *reg, Journal *journal, const Fields *fields) {
    if (lex_unknown(fields, LOG_KEYS, 2) || !lex_require(fields, LOG_KEYS, 2)) {
        return ST_BAD_ARG;
    }
    Task *task = reg_get(reg, lex_get(fields, "id"));
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t minutes = 0;
    if (!lex_int(lex_get(fields, "minutes"), 1, 1440, &minutes) ||
        dom_status(task) == STATUS_DONE || minutes > dom_remaining(task)) {
        return ST_BAD_ARG;
    }
    jrn_capture(journal, reg);
    task->spent += minutes;
    printf("OK LOG id=%s spent=%" PRId64 " remaining=%" PRId64 " status=%s\n",
           task->id, task->spent, dom_remaining(task), dom_status_name(dom_status(task)));
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const Fields *fields) {
    if (lex_unknown(fields, ID_KEYS, 1) || !lex_require(fields, ID_KEYS, 1)) {
        return ST_BAD_ARG;
    }
    Task *task = reg_get(reg, lex_get(fields, "id"));
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    char id[MAX_ID_LEN + 1];
    strcpy(id, task->id);
    jrn_capture(journal, reg);
    reg_remove(reg, id);
    printf("OK REMOVE id=%s\n", id);
    return ST_OK;
}

StatusCode ops_filter(const Registry *reg, const Fields *fields) {
    Query query;
    if (!srch_decode_filter(fields, &query)) {
        return ST_BAD_ARG;
    }
    Task source[MAX_TASKS];
    Task rows[MAX_TASKS];
    int count = reg_all(reg, source, MAX_TASKS);
    int selected = srch_select(source, count, &query, rows, MAX_TASKS);
    printf("COUNT %d\n", selected);
    for (int index = 0; index < selected; index++) {
        met_render_task(&rows[index]);
    }
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const Fields *fields) {
    if (lex_unknown(fields, N_KEYS, 1) || !lex_require(fields, N_KEYS, 1)) {
        return ST_BAD_ARG;
    }
    int64_t steps = 0;
    if (!lex_int(lex_get(fields, "n"), 1, 100000, &steps)) {
        return ST_BAD_ARG;
    }
    int64_t restored = 0;
    if (!jrn_rollback(journal, steps, reg, &restored)) {
        return ST_RANGE;
    }
    printf("OK ROLLBACK n=%" PRId64 " tasks=%" PRId64 "\n", steps, restored);
    return ST_OK;
}
