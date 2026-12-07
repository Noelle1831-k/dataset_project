#include "common.h"

static const char *const STATUS_CHOICES[] = {"OPEN", "ACTIVE", "COMPLETE", "ALL"};
static const char *const SORT_CHOICES[] = {
    "TASK", "SKILL", "EFFORT", "PRIORITY", "PROGRESS", "EMP", "NAME"
};
static const char *const ORDER_CHOICES[] = {"ASC", "DESC"};
static const char *const FILTER_KEYS[] = {"status", "sort", "order", "limit"};

static char g_sort[16];
static bool g_descending = false;

static const char *owner_text(const Task *task) {
    return task->owner[0] == '\0' ? "~" : task->owner;
}

static int64_t sort_number(const Task *task) {
    if (strcmp(g_sort, "SKILL") == 0) {
        return task->skill;
    }
    if (strcmp(g_sort, "EFFORT") == 0) {
        return task->effort;
    }
    if (strcmp(g_sort, "PRIORITY") == 0) {
        return task->priority;
    }
    if (strcmp(g_sort, "PROGRESS") == 0) {
        return task->progress;
    }
    return 0;
}

static const char *sort_text(const Task *task) {
    if (strcmp(g_sort, "EMP") == 0) {
        return owner_text(task);
    }
    if (strcmp(g_sort, "NAME") == 0) {
        return task->title;
    }
    return task->ident;
}

static int compare_key(const Task *left, const Task *right) {
    if (strcmp(g_sort, "TASK") == 0 || strcmp(g_sort, "EMP") == 0
        || strcmp(g_sort, "NAME") == 0) {
        int text = strcmp(sort_text(left), sort_text(right));
        if (text != 0) {
            return g_descending ? -text : text;
        }
    } else {
        int64_t a = sort_number(left);
        int64_t b = sort_number(right);
        if (a != b) {
            if (g_descending) {
                return a > b ? -1 : 1;
            }
            return a < b ? -1 : 1;
        }
    }
    return strcmp(left->ident, right->ident);
}

static int cmp_rows(const void *left, const void *right) {
    Task *const *a = (Task *const *)left;
    Task *const *b = (Task *const *)right;
    return compare_key(*a, *b);
}

static void render_row(const Task *task) {
    const char *owner = task->owner[0] == '\0' ? "-" : task->owner;
    printf("ROW task=%s emp=%s status=%s progress=%" PRId64
           " skill=%" PRId64 " effort=%" PRId64 " priority=%" PRId64 "\n",
           task->ident, owner, dom_state_name(task->state), task->progress,
           task->skill, task->effort, task->priority);
}

StatusCode srch_filter(Registry *reg, const Fields *fields) {
    StatusCode status = lex_check_keys(fields, FILTER_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    char status_buffer[16];
    char sort_buffer[16];
    char order_buffer[16];
    const char *status_name = NULL;
    const char *sort_name = NULL;
    const char *order_name = NULL;
    int64_t limit = 200;
    status = lex_enum(fields, "status", STATUS_CHOICES, 4, "ALL",
                      status_buffer, sizeof status_buffer, &status_name);
    if (status != ST_OK) {
        return status;
    }
    status = lex_enum(fields, "sort", SORT_CHOICES, 7, "TASK",
                      sort_buffer, sizeof sort_buffer, &sort_name);
    if (status != ST_OK) {
        return status;
    }
    status = lex_enum(fields, "order", ORDER_CHOICES, 2, "ASC",
                      order_buffer, sizeof order_buffer, &order_name);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int_opt(fields, "limit", 0, 200, 200, &limit);
    if (status != ST_OK) {
        return status;
    }
    (void)strcpy(g_sort, sort_name);
    g_descending = strcmp(order_name, "DESC") == 0;
    Task *rows[MAX_TASK];
    int count = reg_task_rows(reg, rows);
    int kept = 0;
    for (int index = 0; index < count; ++index) {
        Task *task = rows[index];
        if (strcmp(status_name, "ALL") != 0
            && strcmp(dom_state_name(task->state), status_name) != 0) {
            continue;
        }
        rows[kept++] = task;
    }
    qsort(rows, (size_t)kept, sizeof(Task *), cmp_rows);
    if (limit < kept) {
        kept = (int)limit;
    }
    for (int index = 0; index < kept; ++index) {
        render_row(rows[index]);
    }
    printf("FILTER count=%d\n", kept);
    return ST_OK;
}
