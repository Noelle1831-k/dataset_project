#include "common.h"

typedef struct {
    char status[16];
    int min_prio;
    int max_due;
    int limit;
    char mode[8];
} FilterSpec;

static bool srch_less(const DomTask *left, const DomTask *right, const char *mode) {
    if (strcmp(mode, "prio") == 0 && left->prio != right->prio) return left->prio > right->prio;
    if (strcmp(mode, "due") == 0 && left->due != right->due) return left->due < right->due;
    if (strcmp(mode, "dur") == 0 && left->dur != right->dur) return left->dur < right->dur;
    if (strcmp(mode, "prio") == 0 && left->due != right->due) return left->due < right->due;
    if (strcmp(mode, "due") == 0 && left->prio != right->prio) return left->prio > right->prio;
    if (strcmp(mode, "dur") == 0 && left->prio != right->prio) return left->prio > right->prio;
    if (strcmp(mode, "prio") == 0 && left->dur != right->dur) return left->dur < right->dur;
    if (strcmp(mode, "due") == 0 && left->dur != right->dur) return left->dur < right->dur;
    if (strcmp(mode, "dur") == 0 && left->due != right->due) return left->due < right->due;
    return strcmp(left->id, right->id) < 0;
}

static void srch_sort_tasks(DomTask *items, int count, const char *mode) {
    int i;
    for (i = 1; i < count; ++i) {
        DomTask key = items[i];
        int j = i - 1;
        while (j >= 0 && srch_less(&key, &items[j], mode)) {
            items[j + 1] = items[j];
            --j;
        }
        items[j + 1] = key;
    }
}

static StatusCode srch_parse_filter(const ParseResult *request, FilterSpec *spec) {
    int i;
    int64_t number = 0;
    strcpy(spec->status, "any");
    spec->min_prio = 1;
    spec->max_due = DUE_MAX;
    spec->limit = LIMIT_MAX;
    strcpy(spec->mode, "id");
    for (i = 0; i < request->nvalues; ++i) {
        const char *key = request->keys[i];
        if (strcmp(key, "status") != 0 && strcmp(key, "min_prio") != 0 &&
            strcmp(key, "max_due") != 0 && strcmp(key, "sort") != 0 &&
            strcmp(key, "limit") != 0) {
            return ST_BAD_ARG;
        }
        if (strcmp(key, "status") == 0) {
            if (strlen(request->vals[i]) >= sizeof(spec->status)) return ST_BAD_ARG;
            strcpy(spec->status, request->vals[i]);
        }
    }
    if (strcmp(spec->status, "any") != 0 && strcmp(spec->status, "pending") != 0 &&
        strcmp(spec->status, "done") != 0) {
        return ST_BAD_ARG;
    }
    if (parse_value(request, "min_prio") != NULL) {
        if (!lex_decode_int(parse_value(request, "min_prio"), 1, 5, &number)) return ST_BAD_ARG;
        spec->min_prio = (int)number;
    }
    if (parse_value(request, "max_due") != NULL) {
        if (!lex_decode_int(parse_value(request, "max_due"), 0, DUE_MAX, &number)) return ST_BAD_ARG;
        spec->max_due = (int)number;
    }
    if (parse_value(request, "limit") != NULL) {
        if (!lex_decode_int(parse_value(request, "limit"), 0, LIMIT_MAX, &number)) return ST_BAD_ARG;
        spec->limit = (int)number;
    }
    if (parse_value(request, "sort") != NULL) {
        const char *value = parse_value(request, "sort");
        if (strcmp(value, "id") != 0 && strcmp(value, "prio") != 0 &&
            strcmp(value, "due") != 0 && strcmp(value, "dur") != 0) {
            return ST_BAD_ARG;
        }
        strcpy(spec->mode, value);
    }
    return ST_OK;
}

StatusCode srch_filter(Registry *reg, const ParseResult *request,
                       char ids[MAX_TASKS][MAX_ID + 1], int *nids) {
    FilterSpec spec;
    DomTask selected[MAX_TASKS];
    int count = 0;
    int i;
    StatusCode code = srch_parse_filter(request, &spec);
    if (code != ST_OK) {
        return code;
    }
    for (i = 0; i < reg->count; ++i) {
        const DomTask *task = &reg->tasks[i];
        if (strcmp(spec.status, "pending") == 0 && task->done != 0) continue;
        if (strcmp(spec.status, "done") == 0 && task->done == 0) continue;
        if (task->prio < spec.min_prio || task->due > spec.max_due) continue;
        selected[count++] = *task;
    }
    srch_sort_tasks(selected, count, spec.mode);
    if (spec.limit < count) {
        count = spec.limit;
    }
    *nids = count;
    for (i = 0; i < count; ++i) {
        memcpy(ids[i], selected[i].id, strlen(selected[i].id) + 1);
    }
    return ST_OK;
}

StatusCode srch_plan(Registry *reg, Plan *plan) {
    char done_ids[MAX_TASKS][MAX_ID + 1];
    char scheduled[MAX_TASKS][MAX_ID + 1];
    DomTask pending[MAX_TASKS];
    int ndone = 0;
    int nsched = 0;
    int npending = 0;
    int i;
    memset(plan, 0, sizeof(*plan));
    for (i = 0; i < reg->count; ++i) {
        const DomTask *task = &reg->tasks[i];
        if (task->done != 0) {
            memcpy(done_ids[ndone], task->id, strlen(task->id) + 1);
            ++ndone;
        } else {
            pending[npending++] = *task;
        }
    }
    while (npending > 0) {
        int chosen = -1;
        int j;
        for (i = 0; i < npending; ++i) {
            bool available = true;
            int d;
            for (d = 0; d < pending[i].ndeps; ++d) {
                int k;
                bool known = false;
                for (k = 0; k < ndone; ++k) {
                    if (strcmp(done_ids[k], pending[i].deps[d]) == 0) known = true;
                }
                for (k = 0; k < nsched; ++k) {
                    if (strcmp(scheduled[k], pending[i].deps[d]) == 0) known = true;
                }
                if (!known) {
                    available = false;
                    break;
                }
            }
            if (available && (chosen < 0 || srch_less(&pending[i], &pending[chosen], "prio"))) {
                chosen = i;
            }
        }
        if (chosen < 0) {
            return ST_BAD_ARG;
        }
        memcpy(plan->order[plan->count], pending[chosen].id, strlen(pending[chosen].id) + 1);
        ++plan->count;
        memcpy(scheduled[nsched], pending[chosen].id, strlen(pending[chosen].id) + 1);
        ++nsched;
        plan->makespan += pending[chosen].dur;
        if (plan->makespan > pending[chosen].due) {
            ++plan->late;
            plan->total_late += plan->makespan - pending[chosen].due;
        }
        for (j = chosen; j + 1 < npending; ++j) {
            pending[j] = pending[j + 1];
        }
        --npending;
    }
    return ST_OK;
}
