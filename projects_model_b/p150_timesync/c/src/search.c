#include "common.h"

static bool filter_range(const char *text, int low, int high, int *out) {
    int64_t value = 0;
    if (!lex_parse_int64(text, &value) || value < low || value > high) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool srch_parse_filters(const TokenList *tokens, SearchSpec *spec) {
    memset(spec, 0, sizeof(*spec));
    for (size_t index = 1; index < tokens->count; ++index) {
        char key[32], value[TOKEN_LEN];
        if (!lex_split_pair(tokens->items[index], key, sizeof(key),
                            value, sizeof(value))) {
            return false;
        }
        if (strcmp(key, "status") == 0) {
            if (!dom_parse_status(value, &spec->status)) return false;
            spec->has_status = true;
        } else if (strcmp(key, "priority") == 0) {
            if (!filter_range(value, 1, 5, &spec->priority)) return false;
            spec->has_priority = true;
        } else if (strcmp(key, "min_priority") == 0) {
            if (!filter_range(value, 1, 5, &spec->min_priority)) return false;
            spec->has_min_priority = true;
        } else if (strcmp(key, "max_priority") == 0) {
            if (!filter_range(value, 1, 5, &spec->max_priority)) return false;
            spec->has_max_priority = true;
        } else if (strcmp(key, "min_score") == 0) {
            if (!filter_range(value, 0, 1000, &spec->min_score)) return false;
            spec->has_min_score = true;
        } else if (strcmp(key, "max_score") == 0) {
            if (!filter_range(value, 0, 1000, &spec->max_score)) return false;
            spec->has_max_score = true;
        } else if (strcmp(key, "start_from") == 0) {
            if (!filter_range(value, 0, DAY_MINUTES, &spec->start_from)) return false;
            spec->has_start_from = true;
        } else if (strcmp(key, "start_to") == 0) {
            if (!filter_range(value, 0, DAY_MINUTES, &spec->start_to)) return false;
            spec->has_start_to = true;
        } else if (strcmp(key, "title") == 0) {
            if (!lex_valid_title(value)) return false;
            snprintf(spec->title, sizeof(spec->title), "%s", value);
            spec->has_title = true;
        } else {
            return false;
        }
    }
    return true;
}

bool srch_matches(const Task *task, const SearchSpec *spec) {
    int score = dom_score(task);
    if (spec->has_status && task->status != spec->status) return false;
    if (spec->has_priority && task->priority != spec->priority) return false;
    if (spec->has_min_priority && task->priority < spec->min_priority) return false;
    if (spec->has_max_priority && task->priority > spec->max_priority) return false;
    if (spec->has_min_score && score < spec->min_score) return false;
    if (spec->has_max_score && score > spec->max_score) return false;
    if (spec->has_start_from && task->start < spec->start_from) return false;
    if (spec->has_start_to && task->start > spec->start_to) return false;
    if (spec->has_title && strcmp(task->title, spec->title) != 0) return false;
    return true;
}

static int compare_filter(const void *left_ptr, const void *right_ptr) {
    const Task *left = (const Task *)left_ptr;
    const Task *right = (const Task *)right_ptr;
    if (left->start != right->start) {
        return left->start < right->start ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const Task *left = (const Task *)left_ptr;
    const Task *right = (const Task *)right_ptr;
    int left_score = dom_score(left);
    int right_score = dom_score(right);
    if (left_score != right_score) return left_score > right_score ? -1 : 1;
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    if (left->start != right->start) {
        return left->start < right->start ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

size_t srch_filtered(const Registry *reg, const SearchSpec *spec,
                     Task *out, size_t cap) {
    size_t count = 0;
    for (size_t index = 0; index < reg->count && count < cap; ++index) {
        if (srch_matches(&reg->tasks[index], spec)) {
            out[count] = reg->tasks[index];
            count += 1;
        }
    }
    qsort(out, count, sizeof(Task), compare_filter);
    return count;
}

size_t srch_leaderboard(const Registry *reg, int limit, Task *out, size_t cap) {
    size_t count = reg->count;
    if (count > cap) count = cap;
    for (size_t index = 0; index < count; ++index) {
        out[index] = reg->tasks[index];
    }
    qsort(out, count, sizeof(Task), compare_rank);
    if ((size_t)limit < count) {
        count = (size_t)limit;
    }
    return count;
}
