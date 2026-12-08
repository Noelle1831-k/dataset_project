#include "common.h"

static bool seen_key(char *seen[], size_t seen_count, const char *key) {
    size_t index;
    for (index = 0; index < seen_count; ++index) {
        if (strcmp(seen[index], key) == 0) {
            return true;
        }
    }
    return false;
}

static bool valid_status(const char *status) {
    return strcmp(status, "ANY") == 0 || strcmp(status, "PENDING") == 0 ||
           strcmp(status, "ACTIVE") == 0 || strcmp(status, "DONE") == 0;
}

StatusCode srch_parse_filter(char *pairs[], size_t count, Filter *filter) {
    char *seen[TOKEN_LIMIT];
    size_t seen_count = 0;
    size_t index;
    memset(filter, 0, sizeof(*filter));
    snprintf(filter->status, sizeof(filter->status), "%s", "ANY");
    for (index = 0; index < count; ++index) {
        char *key;
        char *raw;
        int64_t value = 0;
        StatusCode status;
        bool is_priority;
        if (!lex_parse_pair(pairs[index], &key, &raw)) {
            return ST_BAD_ARG;
        }
        if (seen_key(seen, seen_count, key)) {
            return ST_BAD_ARG;
        }
        seen[seen_count++] = key;
        if (strcmp(key, "status") == 0) {
            if (!valid_status(raw)) {
                return ST_BAD_FIELD;
            }
            snprintf(filter->status, sizeof(filter->status), "%s", raw);
            continue;
        }
        if (strcmp(key, "priority") != 0 && strcmp(key, "min_priority") != 0 &&
            strcmp(key, "min_start") != 0 && strcmp(key, "max_start") != 0) {
            return ST_BAD_FIELD;
        }
        is_priority = strcmp(key, "priority") == 0 ||
                      strcmp(key, "min_priority") == 0;
        status = lex_parse_uint(raw, is_priority ? MIN_PRIORITY : 0,
                                is_priority ? MAX_PRIORITY : MAX_MINUTE,
                                &value);
        if (status != ST_OK) {
            return status;
        }
        if (strcmp(key, "priority") == 0) {
            filter->has_priority = true;
            filter->priority = value;
        } else if (strcmp(key, "min_priority") == 0) {
            filter->has_min_priority = true;
            filter->min_priority = value;
        } else if (strcmp(key, "min_start") == 0) {
            filter->has_min_start = true;
            filter->min_start = value;
        } else {
            filter->has_max_start = true;
            filter->max_start = value;
        }
    }
    return ST_OK;
}

static bool filter_before(const Task *left, const Task *right) {
    if (left->start != right->start) {
        return left->start < right->start;
    }
    if (left->priority != right->priority) {
        return left->priority > right->priority;
    }
    return strcmp(left->id, right->id) < 0;
}

static bool rank_before(const Task *left, const Task *right) {
    int64_t left_score = dom_score(left);
    int64_t right_score = dom_score(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left->priority != right->priority) {
        return left->priority > right->priority;
    }
    if (left->start != right->start) {
        return left->start < right->start;
    }
    return strcmp(left->id, right->id) < 0;
}

static void sort_tasks(Task *items, size_t count,
                       bool (*before)(const Task *, const Task *)) {
    size_t index;
    for (index = 1; index < count; ++index) {
        Task key = items[index];
        size_t cursor = index;
        while (cursor > 0 && before(&key, &items[cursor - 1])) {
            items[cursor] = items[cursor - 1];
            cursor--;
        }
        items[cursor] = key;
    }
}

size_t srch_filter(Registry *registry, const Filter *filter, Task **items) {
    Task *selected;
    size_t count = 0;
    size_t index;
    *items = NULL;
    if (reg_count(registry) == 0) {
        return 0;
    }
    selected = (Task *)malloc(reg_count(registry) * sizeof(Task));
    if (selected == NULL) {
        return 0;
    }
    for (index = 0; index < reg_count(registry); ++index) {
        Task *task = reg_at(registry, index);
        const char *status = dom_status(task);
        if (strcmp(filter->status, "ANY") != 0 &&
            strcmp(filter->status, status) != 0) {
            continue;
        }
        if (filter->has_priority && task->priority != filter->priority) {
            continue;
        }
        if (filter->has_min_priority && task->priority < filter->min_priority) {
            continue;
        }
        if (filter->has_min_start && task->start < filter->min_start) {
            continue;
        }
        if (filter->has_max_start && task->start > filter->max_start) {
            continue;
        }
        selected[count++] = *task;
    }
    sort_tasks(selected, count, filter_before);
    *items = selected;
    return count;
}

size_t srch_rank(Registry *registry, int64_t limit, Task **items) {
    Task *ranked;
    size_t count = reg_count(registry);
    size_t index;
    *items = NULL;
    if (count == 0) {
        return 0;
    }
    ranked = (Task *)malloc(count * sizeof(Task));
    if (ranked == NULL) {
        return 0;
    }
    for (index = 0; index < count; ++index) {
        ranked[index] = *reg_at(registry, index);
    }
    sort_tasks(ranked, count, rank_before);
    if (limit >= 0 && (size_t)limit < count) {
        count = (size_t)limit;
    }
    *items = ranked;
    return count;
}
