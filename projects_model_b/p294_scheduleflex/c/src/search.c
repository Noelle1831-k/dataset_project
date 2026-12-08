#include "common.h"

static bool one_of(const char *text, const char *const choices[], size_t count) {
    size_t index;
    for (index = 0; index < count; index++) {
        if (strcmp(text, choices[index]) == 0) {
            return true;
        }
    }
    return false;
}

static int64_t field_value(const Task *task, const char *field) {
    if (strcmp(field, "prio") == 0) {
        return task->prio;
    }
    if (strcmp(field, "dur") == 0) {
        return task->dur;
    }
    if (strcmp(field, "deadline") == 0) {
        return task->deadline;
    }
    return task->start;
}

static bool matches(int64_t value, const char *op, int64_t target) {
    if (strcmp(op, "lt") == 0) {
        return value < target;
    }
    if (strcmp(op, "lte") == 0) {
        return value <= target;
    }
    if (strcmp(op, "eq") == 0) {
        return value == target;
    }
    if (strcmp(op, "gte") == 0) {
        return value >= target;
    }
    return value > target;
}

bool srch_build_filter(const ParsedLine *line, FilterSpec *spec,
                       char error[ERROR_SIZE]) {
    const char *optional[] = {"field", "op", "value", "status", "sort", "order",
                              "limit"};
    const char *fields[] = {"prio", "dur", "deadline", "start"};
    const char *ops[] = {"lt", "lte", "eq", "gte", "gt"};
    const char *statuses[] = {"ALL", "SCHEDULED", "UNSCHEDULED"};
    const char *sorts[] = {"id", "prio", "dur", "deadline", "start"};
    const char *orders[] = {"asc", "desc"};
    const char *field = lex_get(line, "field");
    const char *op = lex_get(line, "op");
    const char *value = lex_get(line, "value");
    size_t parts = (field != NULL) + (op != NULL) + (value != NULL);
    memset(spec, 0, sizeof(*spec));
    if (!lex_require(line, NULL, 0, optional, 7, error)) {
        return false;
    }
    if (parts != 0 && parts != 3) {
        strcpy(error, "SYNTAX");
        return false;
    }
    if (parts == 3) {
        if (!one_of(field, fields, 4) || !one_of(op, ops, 5)) {
            strcpy(error, "SYNTAX");
            return false;
        }
        spec->has_predicate = true;
        strcpy(spec->field, field);
        strcpy(spec->op, op);
        if (!lex_int(value, &spec->value, error)) {
            return false;
        }
    }
    if (lex_get(line, "status") != NULL) {
        if (!one_of(lex_get(line, "status"), statuses, 3)) {
            strcpy(error, "SYNTAX");
            return false;
        }
        strcpy(spec->status, lex_get(line, "status"));
    }
    if (lex_get(line, "sort") != NULL) {
        if (!one_of(lex_get(line, "sort"), sorts, 5)) {
            strcpy(error, "SYNTAX");
            return false;
        }
        strcpy(spec->sort, lex_get(line, "sort"));
    } else {
        strcpy(spec->sort, "id");
    }
    if (lex_get(line, "order") != NULL) {
        if (!one_of(lex_get(line, "order"), orders, 2)) {
            strcpy(error, "SYNTAX");
            return false;
        }
        strcpy(spec->order, lex_get(line, "order"));
    } else {
        strcpy(spec->order, "asc");
    }
    if (lex_get(line, "limit") != NULL) {
        int64_t limit;
        if (!lex_int(lex_get(line, "limit"), &limit, error)) {
            return false;
        }
        if (limit < 1 || limit > 1000) {
            strcpy(error, "RANGE");
            return false;
        }
        spec->has_limit = true;
        spec->limit = (size_t)limit;
    }
    if (lex_get(line, "status") == NULL) {
        strcpy(spec->status, "ALL");
    }
    return true;
}

static int compare_tasks(const Task *left, const Task *right, const FilterSpec *spec) {
    int base;
    int64_t lv;
    int64_t rv;
    if (strcmp(spec->sort, "id") == 0) {
        base = strcmp(left->id, right->id);
        return strcmp(spec->order, "asc") == 0 ? base : -base;
    }
    lv = field_value(left, spec->sort);
    rv = field_value(right, spec->sort);
    if (lv != rv) {
        base = lv < rv ? -1 : 1;
        return strcmp(spec->order, "asc") == 0 ? base : -base;
    }
    return strcmp(left->id, right->id);
}

bool srch_apply(const Registry *registry, const FilterSpec *spec, TaskList *out) {
    size_t index;
    memset(out, 0, sizeof(*out));
    for (index = 0; index < reg_count(registry); index++) {
        const Task *task = reg_at(registry, index);
        if (strcmp(spec->status, "ALL") != 0 &&
            strcmp(dom_status(task), spec->status) != 0) {
            continue;
        }
        if (spec->has_predicate &&
            !matches(field_value(task, spec->field), spec->op, spec->value)) {
            continue;
        }
        if (out->count == out->capacity) {
            size_t capacity = out->capacity == 0 ? 8 : out->capacity * 2;
            Task *grown = (Task *)realloc(out->tasks, capacity * sizeof(Task));
            if (grown == NULL) {
                task_list_free(out);
                return false;
            }
            out->tasks = grown;
            out->capacity = capacity;
        }
        out->tasks[out->count++] = *task;
    }
    for (index = 1; index < out->count; index++) {
        Task key = out->tasks[index];
        size_t position = index;
        while (position > 0 &&
               compare_tasks(&out->tasks[position - 1], &key, spec) > 0) {
            out->tasks[position] = out->tasks[position - 1];
            position--;
        }
        out->tasks[position] = key;
    }
    if (spec->has_limit && out->count > spec->limit) {
        out->count = spec->limit;
    }
    return true;
}

void task_list_free(TaskList *list) {
    free(list->tasks);
    memset(list, 0, sizeof(*list));
}
