#include "common.h"

typedef enum {
    SORT_DEADLINE = 0,
    SORT_PRIORITY = 1,
    SORT_RATIO = 2,
    SORT_ID = 3
} SortKind;

static bool text_after(const DomTask *left, const DomTask *right) {
    return strcmp(left->id, right->id) > 0;
}

static bool task_before(const DomTask *left, const DomTask *right,
                        SortKind kind) {
    int64_t lr;
    int64_t rr;
    switch (kind) {
    case SORT_DEADLINE:
        if (left->deadline != right->deadline) {
            return left->deadline < right->deadline;
        }
        if (left->priority != right->priority) {
            return left->priority < right->priority;
        }
        return strcmp(left->id, right->id) < 0;
    case SORT_PRIORITY:
        if (left->priority != right->priority) {
            return left->priority < right->priority;
        }
        if (left->deadline != right->deadline) {
            return left->deadline < right->deadline;
        }
        return strcmp(left->id, right->id) < 0;
    case SORT_RATIO:
        lr = task_ratio_bp(left);
        rr = task_ratio_bp(right);
        if (lr != rr) {
            return lr > rr;
        }
        return strcmp(left->id, right->id) < 0;
    default:
        return !text_after(left, right);
    }
}

static void sort_rows(const DomTask **rows, int count, SortKind kind) {
    int i;
    for (i = 1; i < count; ++i) {
        const DomTask *held = rows[i];
        int j = i - 1;
        while (j >= 0 && task_before(held, rows[j], kind)) {
            rows[j + 1] = rows[j];
            --j;
        }
        rows[j + 1] = held;
    }
}

static bool row_matches(const DomTask *task, const char *state) {
    if (strcmp(state, "all") == 0) {
        return true;
    }
    if (strcmp(state, "open") == 0) {
        return task_is_open(task);
    }
    return task_is_done(task);
}

void op_query(const Registry *reg, const LexPairs *pairs, OutBuf *out) {
    const DomTask *rows[MAX_TASKS];
    const char *state;
    const char *sort_raw;
    int64_t limit = 0;
    int count = 0;
    int i;
    int shown;
    char line[OUT_COLS];
    if (!lex_required(pairs, "state sort limit") ||
        !lex_allowed(pairs, "state sort limit")) {
        out_error(out, "SYNTAX");
        return;
    }
    state = lex_get(pairs, "state");
    sort_raw = lex_get(pairs, "sort");
    if ((strcmp(state, "all") != 0 && strcmp(state, "open") != 0 &&
         strcmp(state, "done") != 0) ||
        (strcmp(sort_raw, "deadline") != 0 &&
         strcmp(sort_raw, "priority") != 0 &&
         strcmp(sort_raw, "ratio") != 0 &&
         strcmp(sort_raw, "id") != 0) ||
        !lex_parse_int(lex_get(pairs, "limit"), 0, 100, &limit)) {
        out_error(out, "BAD_ARG");
        return;
    }
    for (i = 0; i < reg->n_tasks; ++i) {
        if (row_matches(&reg->tasks[i], state)) {
            rows[count++] = &reg->tasks[i];
        }
    }
    if (count > 1) {
        sort_rows(rows, count, strcmp(sort_raw, "deadline") == 0
                                 ? SORT_DEADLINE
                                 : strcmp(sort_raw, "priority") == 0
                                       ? SORT_PRIORITY
                                       : strcmp(sort_raw, "ratio") == 0
                                             ? SORT_RATIO
                                             : SORT_ID);
    }
    shown = count;
    if (limit > 0 && limit < (int64_t)shown) {
        shown = (int)limit;
    }
    snprintf(line, sizeof(line), "RESULT count=%d", count);
    out_add(out, line);
    for (i = 0; i < shown; ++i) {
        const DomTask *task = rows[i];
        snprintf(line, sizeof(line),
                 "ROW %s %s p=%" PRId64 " due=%" PRId64 " done=%" PRId64
                 " est=%" PRId64 " bp=%" PRId64 " state=%s",
                 task->id, task->title, task->priority, task->deadline,
                 task->done, task->estimate, task_ratio_bp(task),
                 task_status(task));
        out_add(out, line);
    }
}
