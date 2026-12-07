#include "common.h"

bool srch_build_query(const Options *options, SearchQuery *query) {
    memset(query, 0, sizeof(*query));
    snprintf(query->sort_key, sizeof(query->sort_key), "%s", "id");
    for (int index = 0; index < options->count; ++index) {
        const Option *option = &options->items[index];
        if (strcmp(option->key, "status") == 0) {
            if (strcmp(option->value, "active") == 0) {
                query->status = DOM_ACTIVE;
            } else if (strcmp(option->value, "paused") == 0) {
                query->status = DOM_PAUSED;
            } else {
                return false;
            }
            query->has_status = true;
        } else if (strcmp(option->key, "min_minutes") == 0
                   || strcmp(option->key, "max_minutes") == 0) {
            int64_t number = 0;
            if (!lex_to_i64(option->value, 0, 1000000000, &number)) {
                return false;
            }
            if (strcmp(option->key, "min_minutes") == 0) {
                query->has_min = true;
                query->min_minutes = number;
            } else {
                query->has_max = true;
                query->max_minutes = number;
            }
        } else if (strcmp(option->key, "sort") == 0) {
            if (strcmp(option->value, "id") != 0
                && strcmp(option->value, "minutes") != 0
                && strcmp(option->value, "vocab") != 0
                && strcmp(option->value, "grammar") != 0
                && strcmp(option->value, "progress") != 0) {
                return false;
            }
            snprintf(query->sort_key, sizeof(query->sort_key), "%s", option->value);
        } else if (strcmp(option->key, "dir") == 0) {
            if (strcmp(option->value, "asc") == 0) {
                query->reverse = false;
            } else if (strcmp(option->value, "desc") == 0) {
                query->reverse = true;
            } else {
                return false;
            }
        } else {
            return false;
        }
    }
    return true;
}

bool srch_matches(const Learner *learner, const SearchQuery *query) {
    if (query->has_status && learner->status != query->status) {
        return false;
    }
    if (query->has_min && learner->minutes < query->min_minutes) {
        return false;
    }
    if (query->has_max && learner->minutes > query->max_minutes) {
        return false;
    }
    return true;
}

int64_t srch_sort_value(const Learner *learner, const char *key) {
    if (strcmp(key, "minutes") == 0) {
        return learner->minutes;
    }
    if (strcmp(key, "vocab") == 0) {
        return learner->vocab;
    }
    if (strcmp(key, "grammar") == 0) {
        return learner->grammar;
    }
    if (strcmp(key, "progress") == 0) {
        return dom_progress_bps(learner);
    }
    return 0;
}

size_t srch_filter(Learner **rows, size_t count, const SearchQuery *query) {
    size_t kept = 0;
    for (size_t index = 0; index < count; ++index) {
        if (srch_matches(rows[index], query)) {
            rows[kept] = rows[index];
            kept += 1;
        }
    }
    return kept;
}

static const char *sort_key_context;
static bool sort_reverse_context;

static int srch_compare_rows(const void *left_ptr, const void *right_ptr) {
    const Learner *left = *(const Learner *const *)left_ptr;
    const Learner *right = *(const Learner *const *)right_ptr;
    if (strcmp(sort_key_context, "id") == 0) {
        int result = strcmp(left->id, right->id);
        return sort_reverse_context ? -result : result;
    }
    int64_t left_value = srch_sort_value(left, sort_key_context);
    int64_t right_value = srch_sort_value(right, sort_key_context);
    if (left_value != right_value) {
        if (sort_reverse_context) {
            return left_value > right_value ? -1 : 1;
        }
        return left_value < right_value ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void srch_sort(Learner **rows, size_t count, const SearchQuery *query) {
    sort_key_context = query->sort_key;
    sort_reverse_context = query->reverse;
    qsort(rows, count, sizeof(Learner *), srch_compare_rows);
}

int64_t srch_metric_value(const Learner *learner, const char *metric) {
    if (strcmp(metric, "minutes") == 0) {
        return learner->minutes;
    }
    if (strcmp(metric, "vocab") == 0) {
        return learner->vocab;
    }
    if (strcmp(metric, "grammar") == 0) {
        return learner->grammar;
    }
    return dom_mastery_bps(learner);
}

static const char *metric_context;

static int srch_compare_rank(const void *left_ptr, const void *right_ptr) {
    const Learner *left = *(const Learner *const *)left_ptr;
    const Learner *right = *(const Learner *const *)right_ptr;
    int64_t left_value = srch_metric_value(left, metric_context);
    int64_t right_value = srch_metric_value(right, metric_context);
    if (left_value != right_value) {
        return left_value > right_value ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

size_t srch_leaderboard(Learner **rows, size_t count, const char *metric,
                        int64_t limit) {
    metric_context = metric;
    qsort(rows, count, sizeof(Learner *), srch_compare_rank);
    if (limit < (int64_t)count) {
        return (size_t)limit;
    }
    return count;
}
