#include "common.h"

static const char *FILTER_KEYS[] = {"owner", "status", "min_priority", "due_before"};

static int compare_tasks(const void *left_ptr, const void *right_ptr)
{
    const Task *left = (const Task *)left_ptr;
    const Task *right = (const Task *)right_ptr;
    int by_id;
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    if (left->due != right->due) {
        return left->due < right->due ? -1 : 1;
    }
    by_id = strcmp(left->id, right->id);
    return by_id;
}

StatusCode srch_filter(const Registry *registry, const Lexed *lexed, Lines *lines)
{
    const char *owner_raw = lex_find(lexed, "owner");
    const char *status_raw = lex_find(lexed, "status");
    int64_t min_priority = 1;
    int64_t due_before = 365;
    int index;
    int count = 0;
    Task *matches;
    char buffer[256];
    if (lex_require(lexed, NULL, 0, FILTER_KEYS, 4) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (owner_raw != NULL && !lex_valid_word(owner_raw, MAX_OWNER)) {
        return ST_RANGE;
    }
    if (status_raw != NULL && !lex_parse_status(status_raw)) {
        return ST_RANGE;
    }
    if (lex_find(lexed, "min_priority") != NULL &&
        !lex_parse_int(lex_find(lexed, "min_priority"), 1, 5, &min_priority)) {
        return ST_RANGE;
    }
    if (lex_find(lexed, "due_before") != NULL &&
        !lex_parse_int(lex_find(lexed, "due_before"), 1, 365, &due_before)) {
        return ST_RANGE;
    }
    matches = (Task *)malloc((size_t)(registry->len == 0 ? 1 : registry->len) * sizeof(Task));
    if (matches == NULL) {
        return ST_SYNTAX;
    }
    for (index = 0; index < registry->len; ++index) {
        const Task *task = &registry->items[index];
        if (owner_raw != NULL && strcmp(task->owner, owner_raw) != 0) continue;
        if (status_raw != NULL && strcmp(dom_status(task->progress), status_raw) != 0) continue;
        if (task->priority < min_priority) continue;
        if (task->due > due_before) continue;
        matches[count] = *task;
        ++count;
    }
    qsort(matches, (size_t)count, sizeof(Task), compare_tasks);
    snprintf(buffer, sizeof(buffer), "FILTER count=%d", count);
    lines_push(lines, buffer);
    for (index = 0; index < count; ++index) {
        lines_push(lines, met_task_line(&matches[index], buffer));
    }
    free(matches);
    return ST_OK;
}
