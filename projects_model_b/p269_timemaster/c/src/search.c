#include "common.h"

static const char *const FILTER_ALLOWED[] = {
    "status", "min_priority", "sort", "top"
};
typedef enum { SORT_ID, SORT_DEADLINE, SORT_PRIORITY, SORT_SCORE } SortMode;
static SortMode active_sort = SORT_SCORE;

static int compare_text(const char *left, const char *right) {
    return strcmp(left, right);
}

static int compare_tasks(const void *left_ptr, const void *right_ptr) {
    Task *left = *(Task *const *)left_ptr;
    Task *right = *(Task *const *)right_ptr;
    int64_t left_score;
    int64_t right_score;
    int64_t left_deadline;
    int64_t right_deadline;
    if (active_sort == SORT_ID) {
        return compare_text(left->tid, right->tid);
    }
    left_score = dom_score(left);
    right_score = dom_score(right);
    left_deadline = dom_effective_deadline(left);
    right_deadline = dom_effective_deadline(right);
    if (active_sort == SORT_DEADLINE) {
        if (left_deadline != right_deadline) {
            return left_deadline < right_deadline ? -1 : 1;
        }
        if (left->priority != right->priority) {
            return left->priority > right->priority ? -1 : 1;
        }
        if (left_score != right_score) {
            return left_score > right_score ? -1 : 1;
        }
        return compare_text(left->tid, right->tid);
    }
    if (active_sort == SORT_PRIORITY) {
        if (left->priority != right->priority) {
            return left->priority > right->priority ? -1 : 1;
        }
        if (left_score != right_score) {
            return left_score > right_score ? -1 : 1;
        }
        if (left_deadline != right_deadline) {
            return left_deadline < right_deadline ? -1 : 1;
        }
        return compare_text(left->tid, right->tid);
    }
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    if (left_deadline != right_deadline) {
        return left_deadline < right_deadline ? -1 : 1;
    }
    return compare_text(left->tid, right->tid);
}

FaultCode srch_filter(Registry *registry, const Command *command) {
    const char *status;
    const char *mode;
    int64_t minimum;
    int64_t top;
    Task *matches[MAX_TASKS];
    int count;
    int kept = 0;
    int index;
    int shown;
    FaultCode fault = lex_require_keys(command, FILTER_ALLOWED, 4, NULL, 0);
    if (fault != FC_NONE) {
        return fault;
    }
    status = lex_get_value(command, "status", "");
    if (*status != '\0' && strcmp(status, TASK_PENDING) != 0 &&
        strcmp(status, TASK_ACTIVE) != 0 && strcmp(status, TASK_DONE) != 0) {
        return FC_ARG;
    }
    fault = lex_decode_i64(lex_get_value(command, "min_priority", "0"),
                           &minimum) == ST_OK ? FC_NONE : FC_ARG;
    if (fault != FC_NONE) {
        return fault;
    }
    mode = lex_get_value(command, "sort", "score");
    fault = lex_decode_i64(lex_get_value(command, "top", "5"), &top) == ST_OK
        ? FC_NONE : FC_ARG;
    if (fault != FC_NONE) {
        return fault;
    }
    if (minimum < 0 || minimum > 9 || top < 1 || top > 1000 ||
        (strcmp(mode, "id") != 0 && strcmp(mode, "deadline") != 0 &&
         strcmp(mode, "priority") != 0 && strcmp(mode, "score") != 0)) {
        return FC_ARG;
    }
    count = reg_collect(registry, *status == '\0' ? NULL : status,
                        matches, MAX_TASKS);
    for (index = 0; index < count; ++index) {
        if (matches[index]->priority >= minimum) {
            matches[kept++] = matches[index];
        }
    }
    if (strcmp(mode, "id") == 0) {
        active_sort = SORT_ID;
    } else if (strcmp(mode, "deadline") == 0) {
        active_sort = SORT_DEADLINE;
    } else if (strcmp(mode, "priority") == 0) {
        active_sort = SORT_PRIORITY;
    } else {
        active_sort = SORT_SCORE;
    }
    qsort(matches, (size_t)kept, sizeof(Task *), compare_tasks);
    shown = top < kept ? (int)top : kept;
    printf("OK FILTER count=%d shown=%d\n", kept, shown);
    for (index = 0; index < shown; ++index) {
        Task *task = matches[index];
        printf("TASK id=%s name=%s status=%s priority=%" PRId64
               " duration=%" PRId64 " progress=%" PRId64
               " deadline=%" PRId64 " score=%" PRId64 "\n",
               task->tid, task->name, dom_status(task), task->priority,
               task->duration, task->progress, task->deadline,
               dom_score(task));
    }
    return FC_NONE;
}
