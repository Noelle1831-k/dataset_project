#include "common.h"

static int cmp_filter(const void *left_ptr, const void *right_ptr)
{
    Task *left = *(Task *const *)left_ptr;
    Task *right = *(Task *const *)right_ptr;
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline ? -1 : 1;
    }
    if (left->id != right->id) {
        return left->id < right->id ? -1 : 1;
    }
    return 0;
}

StatusCode srch_read_filter(const LexLine *line, FilterSpec *out)
{
    const char *category = lex_find(line, "category");
    const char *status = lex_find(line, "status");
    const char *minprio = lex_find(line, "minprio");
    StatusCode code = ST_OK;
    memset(out, 0, sizeof(*out));
    if (category != NULL) {
        out->has_category = true;
        code = dom_parse_category(category, out->category);
        if (code != ST_OK) return code;
    }
    if (status != NULL) {
        out->has_status = true;
        code = dom_parse_status(status, out->status);
        if (code != ST_OK) return code;
    }
    if (minprio != NULL) {
        out->has_min_priority = true;
        code = lex_parse_i64(minprio, 0, 100, &out->min_priority);
        if (code != ST_OK) return code;
    }
    return ST_OK;
}

size_t srch_select(Task **tasks, size_t count, const FilterSpec *spec, Task **out)
{
    size_t i = 0;
    size_t selected = 0;
    for (i = 0; i < count; ++i) {
        if (spec->has_category && strcmp(tasks[i]->category, spec->category) != 0) {
            continue;
        }
        if (spec->has_status && strcmp(tasks[i]->status, spec->status) != 0) {
            continue;
        }
        if (spec->has_min_priority && tasks[i]->priority < spec->min_priority) {
            continue;
        }
        out[selected++] = tasks[i];
    }
    qsort(out, selected, sizeof(Task *), cmp_filter);
    return selected;
}

StatusCode srch_print_filter(Task **tasks, size_t count, const LexLine *line)
{
    FilterSpec spec;
    Task *selected[MAX_TASKS];
    size_t chosen = 0;
    size_t i = 0;
    StatusCode status = srch_read_filter(line, &spec);
    if (status != ST_OK) {
        return status;
    }
    chosen = srch_select(tasks, count, &spec, selected);
    printf("COUNT %zu\n", chosen);
    for (i = 0; i < chosen; ++i) {
        printf("TASK id=%" PRId64 " title=%s cat=%s priority=%" PRId64
               " duration=%" PRId64 " deadline=%" PRId64 " status=%s start=%" PRId64 "\n",
               selected[i]->id, selected[i]->title, selected[i]->category,
               selected[i]->priority, selected[i]->duration, selected[i]->deadline,
               selected[i]->status, selected[i]->start);
    }
    return ST_OK;
}
