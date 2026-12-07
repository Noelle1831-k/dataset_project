#include "common.h"

static const char *const FILTER_ALLOWED[] = {
    "id", "priority", "category", "min_effort", "max_effort",
    "min_deadline", "max_deadline", "sort", "order", "limit"
};

static int compare_primary(const Task *left, const Task *right,
                           const char *field, bool descending) {
    int64_t a;
    int64_t b;
    if (strcmp(field, "id") == 0) {
        int order = strcmp(left->id, right->id);
        if (order == 0) {
            return 0;
        }
        return descending ? -order : order;
    }
    if (strcmp(field, "score") == 0) {
        a = dom_score(left);
        b = dom_score(right);
    } else if (strcmp(field, "priority") == 0) {
        a = left->priority;
        b = right->priority;
    } else if (strcmp(field, "effort") == 0) {
        a = left->effort;
        b = right->effort;
    } else {
        a = left->deadline;
        b = right->deadline;
    }
    if (a == b) {
        return 0;
    }
    if (descending) {
        return a < b ? 1 : -1;
    }
    return a < b ? -1 : 1;
}

static void stable_sort(Task *items, int count, const char *field, bool descending) {
    int index;
    for (index = 1; index < count; ++index) {
        Task key = items[index];
        int slot = index - 1;
        while (slot >= 0 && compare_primary(&key, &items[slot], field, descending) < 0) {
            items[slot + 1] = items[slot];
            slot--;
        }
        items[slot + 1] = key;
    }
}

static bool matches_filter(const Task *task, const Args *args, StatusCode *status) {
    int64_t value;
    *status = ST_OK;
    if (args_has(args, "id") && strcmp(task->id, args_get(args, "id")) != 0) {
        return false;
    }
    if (args_has(args, "priority")) {
        *status = lex_decode_int(args, "priority", true, &value, NULL);
        if (*status != ST_OK || task->priority != value) {
            return false;
        }
    }
    if (args_has(args, "category") &&
        strcmp(task->category, args_get(args, "category")) != 0) {
        return false;
    }
    if (args_has(args, "min_effort")) {
        *status = lex_decode_int(args, "min_effort", true, &value, NULL);
        if (*status != ST_OK || task->effort < value) {
            return false;
        }
    }
    if (args_has(args, "max_effort")) {
        *status = lex_decode_int(args, "max_effort", true, &value, NULL);
        if (*status != ST_OK || task->effort > value) {
            return false;
        }
    }
    if (args_has(args, "min_deadline")) {
        *status = lex_decode_int(args, "min_deadline", true, &value, NULL);
        if (*status != ST_OK || task->deadline < value) {
            return false;
        }
    }
    if (args_has(args, "max_deadline")) {
        *status = lex_decode_int(args, "max_deadline", true, &value, NULL);
        if (*status != ST_OK || task->deadline > value) {
            return false;
        }
    }
    return true;
}

StatusCode srch_filter(const Registry *registry, const Args *args,
                       Task *out, int *out_count) {
    StatusCode status;
    int index;
    int count = 0;
    int limit = 100;
    const char *field;
    const char *order;
    bool descending;
    status = lex_require(args, FILTER_ALLOWED, 10, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    field = args_has(args, "sort") ? args_get(args, "sort") : "id";
    order = args_has(args, "order") ? args_get(args, "order") : "asc";
    if (strcmp(field, "score") != 0 && strcmp(field, "id") != 0 &&
        strcmp(field, "priority") != 0 && strcmp(field, "effort") != 0 &&
        strcmp(field, "deadline") != 0) {
        return ST_DOMAIN;
    }
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        return ST_DOMAIN;
    }
    if (args_has(args, "limit")) {
        int64_t decoded;
        status = lex_decode_int(args, "limit", true, &decoded, NULL);
        if (status != ST_OK) {
            return status;
        }
        if (decoded < 1 || decoded > 100) {
            return ST_DOMAIN;
        }
        limit = (int)decoded;
    }
    for (index = 0; index < registry->count; ++index) {
        StatusCode match_status;
        if (matches_filter(&registry->tasks[index], args, &match_status)) {
            out[count] = registry->tasks[index];
            count++;
        }
        if (match_status != ST_OK) {
            return match_status;
        }
    }
    stable_sort(out, count, "id", false);
    descending = strcmp(order, "desc") == 0;
    if (strcmp(field, "id") != 0) {
        stable_sort(out, count, field, descending);
    } else if (descending) {
        stable_sort(out, count, "id", true);
    }
    if (count > limit) {
        count = limit;
    }
    *out_count = count;
    return ST_OK;
}

bool srch_before_score(const Task *left, const Task *right) {
    int64_t a = dom_score(left);
    int64_t b = dom_score(right);
    if (a != b) {
        return a > b;
    }
    return strcmp(left->id, right->id) < 0;
}

bool srch_same_id(const Task *left, const Task *right) {
    return strcmp(left->id, right->id) == 0;
}

void srch_leaderboard(const Registry *registry, int64_t k, Task *out, int *out_count) {
    int index;
    int count = registry->count;
    for (index = 0; index < count; ++index) {
        out[index] = registry->tasks[index];
    }
    stable_sort(out, count, "id", false);
    for (index = 1; index < count; ++index) {
        Task key = out[index];
        int slot = index - 1;
        while (slot >= 0 && srch_before_score(&key, &out[slot])) {
            out[slot + 1] = out[slot];
            slot--;
        }
        out[slot + 1] = key;
    }
    if ((int64_t)count > k) {
        count = (int)k;
    }
    *out_count = count;
}
