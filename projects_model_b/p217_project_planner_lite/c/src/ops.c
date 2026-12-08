#include "common.h"

static const char *const ADD_KEYS[] = {"id", "title", "prio", "est", "due"};
static const char *const UPD_KEYS[] = {"id", "prio", "est", "due", "title"};
static const char *const MOVE_KEYS[] = {"id", "to"};
static const char *const ID_KEYS[] = {"id"};
static const char *const N_KEYS[] = {"n"};
static const char *const FILTER_KEYS[] = {"status", "prio_min", "due_max"};
static const char *const LB_KEYS[] = {"k"};

void plan_init(Planner *pl, Registry *reg, Journal *journal) {
    pl->reg = reg;
    pl->journal = journal;
    pl->tick = 0;
}

static StatusCode op_add(Planner *pl, const LexLine *line) {
    StatusCode st = lex_check_keys(line, ADD_KEYS, 5);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(line, ADD_KEYS, 5);
    if (st != ST_OK) {
        return st;
    }
    const char *id = line->vals[lex_find(line, "id")];
    const char *title = line->vals[lex_find(line, "title")];
    if (!lex_id_ok(id) || !lex_title_ok(title)) {
        return ST_BAD_TOKEN;
    }
    int64_t prio = 0;
    int64_t est = 0;
    int64_t due = 0;
    st = lex_int(line->vals[lex_find(line, "prio")], 0, 10, &prio);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(line->vals[lex_find(line, "est")], 1, 100, &est);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(line->vals[lex_find(line, "due")], 0, 10000, &due);
    if (st != ST_OK) {
        return st;
    }
    if (reg_get(pl->reg, id) != NULL) {
        return ST_DUP_ID;
    }
    if (pl->reg->count >= MAX_TASKS) {
        return ST_CAPACITY;
    }
    if (!jrn_push(pl->journal, pl->reg, pl->tick)) {
        return ST_CAPACITY;
    }
    Task task;
    dom_make_task(&task, id, title, prio, est, due);
    reg_add(pl->reg, &task);
    printf("OK ADD %s tick=%" PRId64 "\n", id, pl->tick);
    return ST_OK;
}

static StatusCode op_update(Planner *pl, const LexLine *line) {
    StatusCode st = lex_check_keys(line, UPD_KEYS, 5);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(line, ID_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    if (lex_find(line, "prio") < 0 && lex_find(line, "est") < 0 &&
        lex_find(line, "due") < 0 && lex_find(line, "title") < 0) {
        return ST_MISSING_ARG;
    }
    const char *id = line->vals[lex_find(line, "id")];
    if (!lex_id_ok(id)) {
        return ST_BAD_TOKEN;
    }
    Task *task = reg_get(pl->reg, id);
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t prio = task->prio;
    int64_t est = task->est;
    int64_t due = task->due;
    const char *title = task->title;
    bool set_prio = false;
    bool set_est = false;
    bool set_due = false;
    bool set_title = false;
    if (lex_find(line, "prio") >= 0) {
        st = lex_int(line->vals[lex_find(line, "prio")], 0, 10, &prio);
        if (st != ST_OK) {
            return st;
        }
        set_prio = true;
    }
    if (lex_find(line, "est") >= 0) {
        st = lex_int(line->vals[lex_find(line, "est")], 1, 100, &est);
        if (st != ST_OK) {
            return st;
        }
        set_est = true;
    }
    if (lex_find(line, "due") >= 0) {
        st = lex_int(line->vals[lex_find(line, "due")], 0, 10000, &due);
        if (st != ST_OK) {
            return st;
        }
        set_due = true;
    }
    if (lex_find(line, "title") >= 0) {
        title = line->vals[lex_find(line, "title")];
        if (!lex_title_ok(title)) {
            return ST_BAD_TOKEN;
        }
        set_title = true;
    }
    if (!jrn_push(pl->journal, pl->reg, pl->tick)) {
        return ST_CAPACITY;
    }
    if (set_prio) {
        task->prio = prio;
    }
    if (set_est) {
        task->est = est;
    }
    if (set_due) {
        task->due = due;
    }
    if (set_title) {
        snprintf(task->title, sizeof task->title, "%s", title);
    }
    task->rev++;
    printf("OK UPDATE %s rev=%" PRId64 "\n", id, task->rev);
    return ST_OK;
}

static StatusCode op_move(Planner *pl, const LexLine *line) {
    StatusCode st = lex_check_keys(line, MOVE_KEYS, 2);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(line, MOVE_KEYS, 2);
    if (st != ST_OK) {
        return st;
    }
    const char *id = line->vals[lex_find(line, "id")];
    if (!lex_id_ok(id)) {
        return ST_BAD_TOKEN;
    }
    TaskStatus dst;
    if (!dom_status_parse(line->vals[lex_find(line, "to")], &dst)) {
        return ST_BAD_STATUS;
    }
    Task *task = reg_get(pl->reg, id);
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    if (task->status == dst) {
        return ST_SAME_STATUS;
    }
    if (!dom_can_move(task->status, dst)) {
        return ST_BAD_TRANSITION;
    }
    if (!jrn_push(pl->journal, pl->reg, pl->tick)) {
        return ST_CAPACITY;
    }
    task->status = dst;
    task->rev++;
    printf("OK MOVE %s %s\n", id, dom_status_text(dst));
    return ST_OK;
}

static StatusCode op_remove(Planner *pl, const LexLine *line) {
    StatusCode st = lex_check_keys(line, ID_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(line, ID_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    const char *id = line->vals[lex_find(line, "id")];
    if (!lex_id_ok(id)) {
        return ST_BAD_TOKEN;
    }
    if (reg_get(pl->reg, id) == NULL) {
        return ST_NOT_FOUND;
    }
    if (!jrn_push(pl->journal, pl->reg, pl->tick)) {
        return ST_CAPACITY;
    }
    reg_remove(pl->reg, id);
    printf("OK REMOVE %s\n", id);
    return ST_OK;
}

static int64_t count_late(const Planner *pl) {
    int64_t late = 0;
    for (int i = 0; i < pl->reg->count; i++) {
        if (dom_is_late(&pl->reg->items[i], pl->tick)) {
            late++;
        }
    }
    return late;
}

static StatusCode op_tick(Planner *pl, const LexLine *line) {
    StatusCode st = lex_check_keys(line, N_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(line, N_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    int64_t step = 0;
    st = lex_int(line->vals[lex_find(line, "n")], 1, 1000, &step);
    if (st != ST_OK) {
        return st;
    }
    pl->tick += step;
    printf("OK TICK tick=%" PRId64 " overdue=%" PRId64 "\n", pl->tick, count_late(pl));
    return ST_OK;
}

static StatusCode op_filter(Planner *pl, const LexLine *line) {
    StatusCode st = lex_check_keys(line, FILTER_KEYS, 3);
    if (st != ST_OK) {
        return st;
    }
    TaskStatus status = TODO;
    bool has_status = false;
    if (lex_find(line, "status") >= 0) {
        if (!dom_status_parse(line->vals[lex_find(line, "status")], &status)) {
            return ST_BAD_STATUS;
        }
        has_status = true;
    }
    int64_t prio_min = 0;
    bool has_prio_min = false;
    if (lex_find(line, "prio_min") >= 0) {
        st = lex_int(line->vals[lex_find(line, "prio_min")], 0, 10, &prio_min);
        if (st != ST_OK) {
            return st;
        }
        has_prio_min = true;
    }
    int64_t due_max = 0;
    bool has_due_max = false;
    if (lex_find(line, "due_max") >= 0) {
        st = lex_int(line->vals[lex_find(line, "due_max")], 0, 10000, &due_max);
        if (st != ST_OK) {
            return st;
        }
        has_due_max = true;
    }
    Task rows[MAX_TASKS];
    int n = srch_select(pl->reg->items, pl->reg->count,
                        has_status ? &status : NULL,
                        has_prio_min ? &prio_min : NULL,
                        has_due_max ? &due_max : NULL, rows);
    printf("COUNT %d\n", n);
    for (int i = 0; i < n; i++) {
        printf("TASK %s %s prio=%" PRId64 " est=%" PRId64 " due=%" PRId64 " score=%" PRId64 "\n",
               rows[i].id, dom_status_text(rows[i].status), rows[i].prio,
               rows[i].est, rows[i].due, dom_score(&rows[i]));
    }
    return ST_OK;
}

static StatusCode op_inspect(Planner *pl, const LexLine *line) {
    StatusCode st = lex_check_keys(line, ID_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(line, ID_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    const char *id = line->vals[lex_find(line, "id")];
    if (!lex_id_ok(id)) {
        return ST_BAD_TOKEN;
    }
    Task *task = reg_get(pl->reg, id);
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    printf("TASK %s %s prio=%" PRId64 " est=%" PRId64 " due=%" PRId64
           " score=%" PRId64 " rev=%" PRId64 " title=%s\n",
           id, dom_status_text(task->status), task->prio, task->est,
           task->due, dom_score(task), task->rev, task->title);
    return ST_OK;
}

static StatusCode op_leaderboard(Planner *pl, const LexLine *line) {
    StatusCode st = lex_check_keys(line, LB_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(line, LB_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    int64_t k = 0;
    st = lex_int(line->vals[lex_find(line, "k")], 1, 100, &k);
    if (st != ST_OK) {
        return st;
    }
    Task rows[MAX_TASKS];
    int n = pl->reg->count;
    memcpy(rows, pl->reg->items, (size_t)n * sizeof(Task));
    srch_sort(rows, n);
    if (k < n) {
        n = (int)k;
    }
    printf("COUNT %d\n", n);
    for (int i = 0; i < n; i++) {
        printf("RANK %d %s score=%" PRId64 "\n", i + 1, rows[i].id, dom_score(&rows[i]));
    }
    return ST_OK;
}

static StatusCode op_report(Planner *pl, const LexLine *line) {
    StatusCode st = lex_check_keys(line, NULL, 0);
    if (st != ST_OK) {
        return st;
    }
    met_report(pl->reg, pl->tick);
    return ST_OK;
}

static StatusCode op_rollback(Planner *pl, const LexLine *line) {
    StatusCode st = lex_check_keys(line, N_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(line, N_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    int64_t count = 0;
    st = lex_int(line->vals[lex_find(line, "n")], 1, 1000, &count);
    if (st != ST_OK) {
        return st;
    }
    int64_t restored = 0;
    int64_t tick = 0;
    if (!jrn_rollback(pl->journal, pl->reg, count, &restored, &tick)) {
        return ST_EMPTY_JOURNAL;
    }
    pl->tick = tick;
    printf("OK ROLLBACK restored=%" PRId64 " tick=%" PRId64 "\n", restored, pl->tick);
    return ST_OK;
}

StatusCode plan_dispatch(Planner *pl, const LexLine *line) {
    if (strcmp(line->cmd, "ADD") == 0) {
        return op_add(pl, line);
    }
    if (strcmp(line->cmd, "UPDATE") == 0) {
        return op_update(pl, line);
    }
    if (strcmp(line->cmd, "MOVE") == 0) {
        return op_move(pl, line);
    }
    if (strcmp(line->cmd, "REMOVE") == 0) {
        return op_remove(pl, line);
    }
    if (strcmp(line->cmd, "TICK") == 0) {
        return op_tick(pl, line);
    }
    if (strcmp(line->cmd, "FILTER") == 0) {
        return op_filter(pl, line);
    }
    if (strcmp(line->cmd, "INSPECT") == 0) {
        return op_inspect(pl, line);
    }
    if (strcmp(line->cmd, "LEADERBOARD") == 0) {
        return op_leaderboard(pl, line);
    }
    if (strcmp(line->cmd, "REPORT") == 0) {
        return op_report(pl, line);
    }
    if (strcmp(line->cmd, "ROLLBACK") == 0) {
        return op_rollback(pl, line);
    }
    return ST_UNKNOWN_CMD;
}
