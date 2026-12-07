#include "common.h"

static char sort_metric[16];
static bool sort_descending;

int64_t srch_metric_value(const Project *project, const char *metric) {
    if (strcmp(metric, "progress") == 0) {
        return project->progress;
    }
    if (strcmp(metric, "spend") == 0) {
        return project->spent;
    }
    if (strcmp(metric, "risk") == 0) {
        return dom_risk(project);
    }
    return 0;
}

static int compare_projects(const void *left_ptr, const void *right_ptr) {
    const Project *left = (const Project *)left_ptr;
    const Project *right = (const Project *)right_ptr;
    if (strcmp(sort_metric, "id") == 0) {
        int order = strcmp(left->ident, right->ident);
        if (sort_descending) {
            return -order;
        }
        return order;
    }
    int64_t lhs = srch_metric_value(left, sort_metric);
    int64_t rhs = srch_metric_value(right, sort_metric);
    if (lhs != rhs) {
        int order = lhs < rhs ? -1 : 1;
        return sort_descending ? -order : order;
    }
    return strcmp(left->ident, right->ident);
}

static void sort_projects(Project *items, int count, const char *metric,
                          bool descending) {
    snprintf(sort_metric, sizeof(sort_metric), "%s", metric);
    sort_descending = descending;
    qsort(items, (size_t)count, sizeof(Project), compare_projects);
}

bool srch_parse_filter(const TokenList *args, FilterSpec *spec, const char **err) {
    if (args->count > 6) {
        *err = "FILTER_ARG";
        return false;
    }
    memset(spec, 0, sizeof(*spec));
    spec->min_progress = 0;
    spec->max_spend = 1000000000000000LL;
    snprintf(spec->sort, sizeof(spec->sort), "id");
    spec->top = 200;
    bool seen_status = false;
    bool seen_min = false;
    bool seen_max = false;
    bool seen_sort = false;
    bool seen_desc = false;
    bool seen_top = false;
    for (int index = 0; index < args->count; index++) {
        char key[32];
        char value[TOKEN_MAX];
        if (!lex_pair(args->items[index], key, value, err)) {
            return false;
        }
        bool duplicate = false;
        if (strcmp(key, "status") == 0) {
            duplicate = seen_status;
            seen_status = true;
            spec->has_status = true;
            const char *choices[] = {"healthy", "watch", "critical", "done"};
            if (!duplicate && !lex_enum(value, choices, 4, spec->status, err)) {
                return false;
            }
        } else if (strcmp(key, "min_progress") == 0) {
            duplicate = seen_min;
            seen_min = true;
            if (!duplicate &&
                !lex_int(value, 0, PROGRESS_MAX, &spec->min_progress, err)) {
                return false;
            }
        } else if (strcmp(key, "max_spend") == 0) {
            duplicate = seen_max;
            seen_max = true;
            if (!duplicate &&
                !lex_int(value, 0, 1000000000000000LL, &spec->max_spend, err)) {
                return false;
            }
        } else if (strcmp(key, "sort") == 0) {
            duplicate = seen_sort;
            seen_sort = true;
            const char *choices[] = {"id", "progress", "spend", "risk"};
            if (!duplicate && !lex_enum(value, choices, 4, spec->sort, err)) {
                return false;
            }
        } else if (strcmp(key, "desc") == 0) {
            duplicate = seen_desc;
            seen_desc = true;
            int64_t flag = 0;
            if (!duplicate && !lex_int(value, 0, 1, &flag, err)) {
                return false;
            }
            spec->desc = flag == 1;
        } else if (strcmp(key, "top") == 0) {
            duplicate = seen_top;
            seen_top = true;
            int64_t amount = 0;
            if (!duplicate && !lex_int(value, 1, 200, &amount, err)) {
                return false;
            }
            spec->top = (int)amount;
        } else {
            *err = "FILTER_ARG";
            return false;
        }
        if (duplicate) {
            *err = "FILTER_ARG";
            return false;
        }
    }
    return true;
}

int srch_filter(const Registry *registry, const FilterSpec *spec,
                Project *out, int capacity) {
    int found = 0;
    for (int index = 0; index < registry->count; index++) {
        const Project *project = &registry->items[index];
        if (spec->has_status && strcmp(dom_status(project), spec->status) != 0) {
            continue;
        }
        if (project->progress < spec->min_progress ||
            project->spent > spec->max_spend) {
            continue;
        }
        if (found < capacity) {
            out[found] = *project;
            found++;
        }
    }
    sort_projects(out, found, spec->sort, spec->desc);
    if (found > spec->top) {
        found = spec->top;
    }
    return found;
}

int srch_leaderboard(const Registry *registry, const char *metric, int top,
                     Project *out, int capacity) {
    int found = 0;
    for (int index = 0; index < registry->count; index++) {
        if (found < capacity) {
            out[found] = registry->items[index];
            found++;
        }
    }
    sort_projects(out, found, metric, true);
    if (found > top) {
        found = top;
    }
    return found;
}
