#include "common.h"

typedef struct {
    Task *task;
    int64_t start;
} Pick;

static int cmp_schedule(const void *left_ptr, const void *right_ptr)
{
    Task *left = *(Task *const *)left_ptr;
    Task *right = *(Task *const *)right_ptr;
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline ? -1 : 1;
    }
    if (left->duration != right->duration) {
        return left->duration < right->duration ? -1 : 1;
    }
    if (left->id != right->id) {
        return left->id < right->id ? -1 : 1;
    }
    return 0;
}

StatusCode ops_register(OperationEngine *engine, const LexLine *line)
{
    Task task;
    StatusCode status = dom_build_task(line, &task);
    if (status != ST_OK) {
        return status;
    }
    if (reg_get(engine->reg, task.id) != NULL) {
        return ST_DUPLICATE;
    }
    status = jrn_capture(engine->journal, engine->reg);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(engine->reg, &task);
    if (status != ST_OK) {
        return status;
    }
    printf("OK REGISTER id=%" PRId64 " total=%zu\n", task.id, reg_count(engine->reg));
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const LexLine *line)
{
    int64_t task_id = 0;
    const char *id = lex_find(line, "id");
    const char *key = lex_find(line, "key");
    const char *value = lex_find(line, "value");
    Task *task = NULL;
    UpdateValue decoded;
    StatusCode status;
    if (id == NULL || key == NULL || value == NULL) {
        return ST_BAD_ARG;
    }
    status = lex_parse_i64(id, 1, 999999, &task_id);
    if (status != ST_OK) {
        return status;
    }
    task = reg_get(engine->reg, task_id);
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    status = dom_decode_update(key, value, &decoded);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_capture(engine->journal, engine->reg);
    if (status != ST_OK) {
        return status;
    }
    status = dom_assign_field(task, key, &decoded);
    if (status != ST_OK) {
        return status;
    }
    printf("OK UPDATE id=%" PRId64 " key=%s total=%zu\n",
           task_id, key, reg_count(engine->reg));
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const LexLine *line)
{
    int64_t task_id = 0;
    const char *id = lex_find(line, "id");
    StatusCode status;
    if (id == NULL) {
        return ST_BAD_ARG;
    }
    status = lex_parse_i64(id, 1, 999999, &task_id);
    if (status != ST_OK) {
        return status;
    }
    if (reg_get(engine->reg, task_id) == NULL) {
        return ST_NOT_FOUND;
    }
    status = jrn_capture(engine->journal, engine->reg);
    if (status != ST_OK) {
        return status;
    }
    reg_remove(engine->reg, task_id);
    printf("OK REMOVE id=%" PRId64 " total=%zu\n", task_id, reg_count(engine->reg));
    return ST_OK;
}

StatusCode ops_schedule(OperationEngine *engine, const LexLine *line)
{
    Task *tasks[MAX_TASKS];
    Task *candidates[MAX_TASKS];
    Pick chosen[MAX_TASKS];
    size_t task_count = 0;
    size_t candidate_count = 0;
    size_t chosen_count = 0;
    size_t i = 0;
    int64_t capacity = 0;
    int64_t cursor = 0;
    bool has_category = lex_find(line, "category") != NULL;
    char category[CATEGORY_CAP];
    const char *capacity_text = lex_find(line, "capacity");
    StatusCode status;
    memset(category, 0, sizeof(category));
    if (capacity_text == NULL) {
        return ST_BAD_ARG;
    }
    status = lex_parse_i64(capacity_text, 1, 10080, &capacity);
    if (status != ST_OK) {
        return status;
    }
    if (has_category) {
        status = dom_parse_category(lex_find(line, "category"), category);
        if (status != ST_OK) {
            return status;
        }
    }
    task_count = reg_task_list(engine->reg, tasks, MAX_TASKS);
    for (i = 0; i < task_count; ++i) {
        if (strcmp(tasks[i]->status, "PENDING") != 0) {
            continue;
        }
        if (has_category && strcmp(tasks[i]->category, category) != 0) {
            continue;
        }
        candidates[candidate_count++] = tasks[i];
    }
    qsort(candidates, candidate_count, sizeof(Task *), cmp_schedule);
    cursor = 0;
    for (i = 0; i < candidate_count; ++i) {
        if (candidates[i]->duration > capacity - cursor) {
            continue;
        }
        chosen[chosen_count].task = candidates[i];
        chosen[chosen_count].start = cursor;
        chosen_count += 1;
        cursor += candidates[i]->duration;
    }
    if (chosen_count > 0) {
        status = jrn_capture(engine->journal, engine->reg);
        if (status != ST_OK) {
            return status;
        }
        for (i = 0; i < chosen_count; ++i) {
            snprintf(chosen[i].task->status, STATUS_CAP, "PLANNED");
            chosen[i].task->start = chosen[i].start;
        }
    }
    printf("OK SCHEDULE count=%zu used=%" PRId64 " remaining=%" PRId64 "\n",
           chosen_count, cursor, capacity - cursor);
    for (i = 0; i < chosen_count; ++i) {
        printf("PLAN id=%" PRId64 " start=%" PRId64 " end=%" PRId64 " priority=%" PRId64 "\n",
               chosen[i].task->id, chosen[i].start,
               chosen[i].start + chosen[i].task->duration, chosen[i].task->priority);
    }
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const LexLine *line)
{
    int64_t steps = 0;
    const char *steps_text = lex_find(line, "steps");
    size_t total = 0;
    StatusCode status;
    if (steps_text == NULL) {
        return ST_BAD_ARG;
    }
    status = lex_parse_i64(steps_text, 1, 64, &steps);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rollback(engine->journal, engine->reg, steps, &total);
    if (status != ST_OK) {
        return status;
    }
    printf("OK ROLLBACK steps=%" PRId64 " total=%zu\n", steps, total);
    return ST_OK;
}
