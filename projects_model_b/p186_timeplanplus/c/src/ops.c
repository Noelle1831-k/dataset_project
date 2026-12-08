#include "common.h"

static bool copy_text(char *dst, size_t capacity, const char *src) {
    size_t len = strlen(src);
    if (len >= capacity) {
        return false;
    }
    memcpy(dst, src, len + 1);
    return true;
}

static bool parse_named(const LexPairs *pairs, const char *key,
                        int64_t low, int64_t high, int64_t *out) {
    const char *raw = lex_get(pairs, key);
    return raw != NULL && lex_parse_int(raw, low, high, out);
}

static bool save_state(Registry *reg, Journal *journal, OutBuf *out) {
    if (!journal_push(journal, reg)) {
        out_error(out, "CAPACITY");
        return false;
    }
    return true;
}

void op_task(Registry *reg, Journal *journal, const LexPairs *pairs, OutBuf *out) {
    const char *mode;
    const char *task_id;
    int idx;
    char line[OUT_COLS];
    if (!lex_required(pairs, "mode id") ||
        !lex_allowed(pairs, "mode id title priority estimate deadline")) {
        out_error(out, "SYNTAX");
        return;
    }
    mode = lex_get(pairs, "mode");
    task_id = lex_get(pairs, "id");
    if ((strcmp(mode, "add") != 0 && strcmp(mode, "update") != 0 &&
         strcmp(mode, "remove") != 0) || !lex_valid_id(task_id)) {
        out_error(out, "BAD_ARG");
        return;
    }

    if (strcmp(mode, "add") == 0) {
        DomTask task;
        int64_t priority;
        int64_t estimate;
        int64_t deadline;
        const char *title;
        if (!lex_has(pairs, "title") || !lex_has(pairs, "priority") ||
            !lex_has(pairs, "estimate") || !lex_has(pairs, "deadline")) {
            out_error(out, "SYNTAX");
            return;
        }
        if (find_task(reg, task_id) >= 0) {
            out_error(out, "EXISTS");
            return;
        }
        title = lex_get(pairs, "title");
        if (!lex_valid_title(title) ||
            !parse_named(pairs, "priority", 1, 5, &priority) ||
            !parse_named(pairs, "estimate", 1, 480, &estimate) ||
            !parse_named(pairs, "deadline", 1, 365, &deadline)) {
            out_error(out, "BAD_ARG");
            return;
        }
        if (reg->n_tasks >= MAX_TASKS) {
            out_error(out, "CAPACITY");
            return;
        }
        memset(&task, 0, sizeof(task));
        if (!copy_text(task.id, sizeof(task.id), task_id) ||
            !copy_text(task.title, sizeof(task.title), title)) {
            out_error(out, "BAD_ARG");
            return;
        }
        task.priority = priority;
        task.estimate = estimate;
        task.deadline = deadline;
        task.done = 0;
        if (!save_state(reg, journal, out)) {
            return;
        }
        add_task(reg, &task);
        snprintf(line, sizeof(line), "OK TASK ADD %s", task_id);
        out_add(out, line);
        return;
    }

    idx = find_task(reg, task_id);
    if (idx < 0) {
        out_error(out, "NOT_FOUND");
        return;
    }
    if (strcmp(mode, "remove") == 0) {
        if (pairs->n != 2) {
            out_error(out, "SYNTAX");
            return;
        }
        if (!save_state(reg, journal, out)) {
            return;
        }
        remove_task(reg, idx);
        snprintf(line, sizeof(line), "OK TASK REMOVE %s", task_id);
        out_add(out, line);
        return;
    }

    if (pairs->n == 2) {
        out_error(out, "SYNTAX");
        return;
    } else {
        bool has_title = lex_has(pairs, "title");
        bool has_priority = lex_has(pairs, "priority");
        bool has_estimate = lex_has(pairs, "estimate");
        bool has_deadline = lex_has(pairs, "deadline");
        int64_t priority = 0;
        int64_t estimate = 0;
        int64_t deadline = 0;
        char new_title[25];
        if (has_title) {
            const char *title = lex_get(pairs, "title");
            if (!lex_valid_title(title)) {
                out_error(out, "BAD_ARG");
                return;
            }
            copy_text(new_title, sizeof(new_title), title);
        }
        if ((has_priority && !parse_named(pairs, "priority", 1, 5, &priority)) ||
            (has_estimate && !parse_named(pairs, "estimate", 1, 480, &estimate)) ||
            (has_deadline && !parse_named(pairs, "deadline", 1, 365, &deadline))) {
            out_error(out, "BAD_ARG");
            return;
        }
        if (!save_state(reg, journal, out)) {
            return;
        }
        if (has_title) {
            copy_text(reg->tasks[idx].title, sizeof(reg->tasks[idx].title), new_title);
        }
        if (has_priority) {
            reg->tasks[idx].priority = priority;
        }
        if (has_estimate) {
            reg->tasks[idx].estimate = estimate;
        }
        if (has_deadline) {
            reg->tasks[idx].deadline = deadline;
        }
        snprintf(line, sizeof(line), "OK TASK UPDATE %s", task_id);
        out_add(out, line);
    }
}

void op_slot(Registry *reg, Journal *journal, const LexPairs *pairs, OutBuf *out) {
    const char *task_id;
    const char *raw;
    int64_t start = 0;
    int64_t minutes = 0;
    int64_t end;
    int idx;
    char line[OUT_COLS];
    if (!lex_required(pairs, "id start minutes") ||
        !lex_allowed(pairs, "id start minutes")) {
        out_error(out, "SYNTAX");
        return;
    }
    task_id = lex_get(pairs, "id");
    raw = lex_get(pairs, "start");
    if (raw == NULL || !lex_parse_int(raw, 0, MAX_SLOT_START, &start)) {
        out_error(out, "BAD_ARG");
        return;
    }
    raw = lex_get(pairs, "minutes");
    if (raw == NULL || !lex_parse_int(raw, 1, MAX_SLOT_MINUTES, &minutes)) {
        out_error(out, "BAD_ARG");
        return;
    }
    end = start + minutes;
    if (!lex_valid_id(task_id) || end > DAY_MINUTES) {
        out_error(out, "BAD_ARG");
        return;
    }
    idx = find_task(reg, task_id);
    if (idx < 0) {
        out_error(out, "NOT_FOUND");
        return;
    }
    if (reg->n_slots >= MAX_SLOTS) {
        out_error(out, "CAPACITY");
        return;
    }
    {
        const DomSlot *other = find_overlap(reg, start, end);
        if (other != NULL) {
            snprintf(line, sizeof(line), "ERR CONFLICT %s", other->task_id);
            out_add(out, line);
            return;
        }
    }
    if (!save_state(reg, journal, out)) {
        return;
    }
    add_slot(reg, task_id, start, minutes);
    snprintf(line, sizeof(line), "OK SLOT %s start=%" PRId64 " end=%" PRId64,
             task_id, start, end);
    out_add(out, line);
}

void op_progress(Registry *reg, Journal *journal, const LexPairs *pairs, OutBuf *out) {
    const char *task_id;
    int64_t minutes = 0;
    int idx;
    char line[OUT_COLS];
    if (!lex_required(pairs, "id minutes") ||
        !lex_allowed(pairs, "id minutes")) {
        out_error(out, "SYNTAX");
        return;
    }
    task_id = lex_get(pairs, "id");
    idx = find_task(reg, task_id);
    if (!lex_valid_id(task_id) ||
        !parse_named(pairs, "minutes", 1, 480, &minutes)) {
        out_error(out, "BAD_ARG");
        return;
    }
    if (idx < 0) {
        out_error(out, "NOT_FOUND");
        return;
    }
    if (task_is_done(&reg->tasks[idx])) {
        out_error(out, "STATE");
        return;
    }
    if (!save_state(reg, journal, out)) {
        return;
    }
    reg->tasks[idx].done += minutes;
    snprintf(line, sizeof(line), "OK PROGRESS %s done=%" PRId64 " status=%s",
             task_id, reg->tasks[idx].done, task_status(&reg->tasks[idx]));
    out_add(out, line);
}

void op_habit(Registry *reg, Journal *journal, const LexPairs *pairs, OutBuf *out) {
    const char *habit_id;
    const char *action;
    int64_t target = 0;
    int idx;
    char line[OUT_COLS];
    if (!lex_required(pairs, "id target action") ||
        !lex_allowed(pairs, "id target action")) {
        out_error(out, "SYNTAX");
        return;
    }
    habit_id = lex_get(pairs, "id");
    action = lex_get(pairs, "action");
    if (!lex_valid_id(habit_id) ||
        !parse_named(pairs, "target", 1, 30, &target) ||
        (strcmp(action, "check") != 0 && strcmp(action, "skip") != 0)) {
        out_error(out, "BAD_ARG");
        return;
    }
    idx = find_habit(reg, habit_id);
    if (idx < 0 && reg->n_habits >= MAX_HABITS) {
        out_error(out, "CAPACITY");
        return;
    }
    if (!save_state(reg, journal, out)) {
        return;
    }
    if (idx < 0) {
        DomHabit fresh;
        memset(&fresh, 0, sizeof(fresh));
        copy_text(fresh.id, sizeof(fresh.id), habit_id);
        fresh.target = target;
        add_habit(reg, &fresh);
        idx = reg->n_habits - 1;
    }
    reg->habits[idx].target = target;
    habit_record(&reg->habits[idx], action);
    snprintf(line, sizeof(line),
             "OK HABIT %s checks=%" PRId64 " streak=%" PRId64
             " best=%" PRId64,
             habit_id, reg->habits[idx].checks,
             reg->habits[idx].streak, reg->habits[idx].best);
    out_add(out, line);
}

void op_rollback(Registry *reg, Journal *journal, const LexPairs *pairs,
                 OutBuf *out) {
    int64_t steps = 0;
    char line[OUT_COLS];
    if (!lex_required(pairs, "steps") ||
        !lex_allowed(pairs, "steps")) {
        out_error(out, "SYNTAX");
        return;
    }
    if (!parse_named(pairs, "steps", 1, 50, &steps)) {
        out_error(out, "BAD_ARG");
        return;
    }
    if (!journal_undo(journal, reg, steps)) {
        out_error(out, "EMPTY");
        return;
    }
    snprintf(line, sizeof(line), "OK ROLLBACK %" PRId64 " history=%" PRId64,
             steps, journal->depth);
    out_add(out, line);
}
