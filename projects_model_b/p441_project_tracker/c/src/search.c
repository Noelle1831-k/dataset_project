#include "common.h"

static bool match_project(const Project *project, const char *status, const char *owner,
                          bool has_min, int64_t min_budget, bool has_max,
                          int64_t max_progress) {
    if (status != NULL && strcmp(project->status, status) != 0) {
        return false;
    }
    if (owner != NULL && strcmp(project->owner, owner) != 0) {
        return false;
    }
    if (has_min && project->budget < min_budget) {
        return false;
    }
    if (has_max && project->progress > max_progress) {
        return false;
    }
    return true;
}

static int primary_compare(const Project *left, const Project *right, const char *key) {
    if (strcmp(key, "budget") == 0) {
        return left->budget < right->budget ? -1 : (left->budget > right->budget ? 1 : 0);
    }
    if (strcmp(key, "progress") == 0) {
        return left->progress < right->progress ? -1 : (left->progress > right->progress ? 1 : 0);
    }
    if (strcmp(key, "due") == 0) {
        return left->due < right->due ? -1 : (left->due > right->due ? 1 : 0);
    }
    int64_t left_risk = dom_risk(left);
    int64_t right_risk = dom_risk(right);
    return left_risk < right_risk ? -1 : (left_risk > right_risk ? 1 : 0);
}

static void sort_projects(Project **items, int count, const char *key, bool descending) {
    if (strcmp(key, "id") == 0) {
        if (descending) {
            for (int i = 0; i < count / 2; i++) {
                Project *swap = items[i];
                items[i] = items[count - 1 - i];
                items[count - 1 - i] = swap;
            }
        }
        return;
    }
    for (int i = 1; i < count; i++) {
        Project *current = items[i];
        int j = i - 1;
        while (j >= 0) {
            int order = primary_compare(items[j], current, key);
            bool move = descending ? order < 0 : order > 0;
            if (!move) {
                break;
            }
            items[j + 1] = items[j];
            j--;
        }
        items[j + 1] = current;
    }
}

const char *srch_filter(const Registry *reg, const Args *args, OutBuf *out) {
    static const char *const optional[] = {"status", "owner", "min_budget",
                                           "max_progress", "sort", "order", "limit"};
    const char *error = require_keys(args, NULL, 0, optional, 7);
    if (error != NULL) {
        return error;
    }
    const char *status = args_get(args, "status");
    if (status != NULL && !dom_status_valid(status)) {
        return "BAD_STATUS";
    }
    char owner[MAX_WORD_LEN + 1];
    const char *owner_text = args_get(args, "owner");
    if (owner_text != NULL && !parse_word(owner_text, 32, owner, sizeof(owner))) {
        return "BAD_OWNER";
    }
    bool has_min = args_has(args, "min_budget");
    int64_t min_budget = 0;
    if (has_min && !parse_int(args_get(args, "min_budget"), 0, MAX_BUDGET, &min_budget)) {
        return "BAD_BUDGET";
    }
    bool has_max = args_has(args, "max_progress");
    int64_t max_progress = 0;
    if (has_max && !parse_int(args_get(args, "max_progress"), 0, MAX_PROGRESS, &max_progress)) {
        return "BAD_PROGRESS";
    }
    const char *sort_key = args_has(args, "sort") ? args_get(args, "sort") : "id";
    if (strcmp(sort_key, "id") != 0 && strcmp(sort_key, "budget") != 0 &&
        strcmp(sort_key, "progress") != 0 && strcmp(sort_key, "due") != 0 &&
        strcmp(sort_key, "risk") != 0) {
        return "BAD_SORT";
    }
    const char *order = args_has(args, "order") ? args_get(args, "order") : "asc";
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        return "BAD_ORDER";
    }
    int64_t limit = MAX_LIMIT;
    if (args_has(args, "limit") && !parse_int(args_get(args, "limit"), 0, MAX_LIMIT, &limit)) {
        return "BAD_LIMIT";
    }
    int count = 0;
    Project **sorted = reg_sorted(reg, &count);
    Project **selected = (Project **)malloc((size_t)(count > 0 ? count : 1) * sizeof(Project *));
    int selected_count = 0;
    for (int i = 0; i < count; i++) {
        Project *project = sorted[i];
        const char *owner_filter = owner_text != NULL ? owner : NULL;
        if (match_project(project, status, owner_filter, has_min, min_budget, has_max, max_progress)) {
            selected[selected_count++] = project;
        }
    }
    sort_projects(selected, selected_count, sort_key, strcmp(order, "desc") == 0);
    if (selected_count > limit) {
        selected_count = (int)limit;
    }
    char line[128];
    snprintf(line, sizeof(line), "COUNT n=%d", selected_count);
    out_line(out, line);
    for (int i = 0; i < selected_count; i++) {
        char rendered[256];
        dom_render(selected[i], rendered, sizeof(rendered));
        out_line(out, rendered);
    }
    free(selected);
    free(sorted);
    return NULL;
}
