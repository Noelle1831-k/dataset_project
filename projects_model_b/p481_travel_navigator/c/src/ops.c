#include "common.h"

static StatusCode shape(const PairMap *pairs, const char *const *required,
                        int required_count, const char *const *optional,
                        int optional_count) {
    for (int index = 0; index < required_count; ++index) {
        if (!pair_has(pairs, required[index])) {
            return ST_BAD_ARG;
        }
    }
    for (int index = 0; index < pairs->count; ++index) {
        const char *key = pairs->items[index].key;
        bool allowed = false;
        for (int slot = 0; slot < required_count; ++slot) {
            if (strcmp(key, required[slot]) == 0) {
                allowed = true;
            }
        }
        for (int slot = 0; slot < optional_count; ++slot) {
            if (strcmp(key, optional[slot]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return ST_FIELD;
        }
    }
    return ST_OK;
}

static void print_error(StatusCode status) {
    printf("%s\n", err_text(status));
}

void ops_init(Ops *ops, Registry *registry) {
    ops->registry = registry;
    jrn_init(&ops->journal);
}

void ops_free(Ops *ops) {
    jrn_free(&ops->journal);
}

static void ops_add(Ops *ops, const PairMap *pairs) {
    static const char *const required[8] = {
        "id", "from", "to", "mode", "minutes", "km", "cost", "safety"
    };
    StatusCode status = shape(pairs, required, 8, NULL, 0);
    if (status != ST_OK) {
        print_error(status);
        return;
    }
    const char *id = pair_get(pairs, "id");
    const char *src = pair_get(pairs, "from");
    const char *dst = pair_get(pairs, "to");
    if (!lex_valid_name(id) || !lex_valid_name(src) ||
        !lex_valid_name(dst)) {
        print_error(ST_BAD_ARG);
        return;
    }
    char mode[MAX_TOKEN];
    strcpy(mode, pair_get(pairs, "mode"));
    lex_upper(mode);
    int64_t minutes = 0;
    int64_t km = 0;
    int64_t cost = 0;
    int64_t safety = 0;
    if (!lex_parse_uint(pair_get(pairs, "minutes"), 0, INT64_MAX, &minutes) ||
        !lex_parse_uint(pair_get(pairs, "km"), 0, INT64_MAX, &km) ||
        !lex_parse_uint(pair_get(pairs, "cost"), 0, INT64_MAX, &cost) ||
        !lex_parse_uint(pair_get(pairs, "safety"), 0, INT64_MAX, &safety)) {
        print_error(ST_BOUNDS);
        return;
    }
    Route route;
    if (!dom_build(&route, id, src, dst, mode, minutes, km, cost, safety,
                   &status)) {
        print_error(status);
        return;
    }
    if (!reg_add(ops->registry, &route)) {
        print_error(ST_DUPLICATE);
        return;
    }
    jrn_record_add(&ops->journal, &route);
    met_print_route("OK ADD", &route);
}

static void ops_update(Ops *ops, const PairMap *pairs) {
    static const char *const required[1] = {"id"};
    static const char *const optional[5] = {
        "minutes", "km", "cost", "safety", "mode"
    };
    StatusCode status = shape(pairs, required, 1, optional, 5);
    if (status != ST_OK) {
        print_error(status);
        return;
    }
    if (pairs->count < 2) {
        print_error(ST_BAD_ARG);
        return;
    }
    Route *found = reg_find(ops->registry, pair_get(pairs, "id"));
    if (found == NULL) {
        print_error(ST_NOT_FOUND);
        return;
    }
    Route next = *found;
    for (int index = 0; index < pairs->count; ++index) {
        const char *field = pairs->items[index].key;
        const char *value = pairs->items[index].value;
        if (strcmp(field, "id") == 0) {
            continue;
        }
        if (strcmp(field, "mode") == 0) {
            char mode[MAX_TOKEN];
            strcpy(mode, value);
            lex_upper(mode);
            if (!dom_replace_mode(&next, mode, &status)) {
                print_error(status);
                return;
            }
        } else {
            int64_t number = 0;
            if (!lex_parse_uint(value, 0, INT64_MAX, &number)) {
                print_error(ST_BOUNDS);
                return;
            }
            if (!dom_replace_number(&next, field, number, &status)) {
                print_error(status);
                return;
            }
        }
    }
    *found = next;
    ops->registry->updates += 1;
    jrn_record_update(&ops->journal, &next);
    met_print_route("OK UPDATE", &next);
}

static void ops_remove(Ops *ops, const PairMap *pairs) {
    static const char *const required[1] = {"id"};
    StatusCode status = shape(pairs, required, 1, NULL, 0);
    if (status != ST_OK) {
        print_error(status);
        return;
    }
    const char *id = pair_get(pairs, "id");
    if (!reg_remove(ops->registry, id)) {
        print_error(ST_NOT_FOUND);
        return;
    }
    jrn_record_remove(&ops->journal, id);
    printf("OK REMOVE id=%s\n", id);
}

static void ops_plan(Ops *ops, const PairMap *pairs) {
    static const char *const required[2] = {"from", "to"};
    static const char *const optional[1] = {"mode"};
    StatusCode status = shape(pairs, required, 2, optional, 1);
    if (status != ST_OK) {
        print_error(status);
        return;
    }
    const char *src = pair_get(pairs, "from");
    const char *dst = pair_get(pairs, "to");
    if (!lex_valid_name(src) || !lex_valid_name(dst) ||
        strcmp(src, dst) == 0) {
        print_error(ST_BAD_ARG);
        return;
    }
    char mode[MAX_TOKEN];
    bool use_mode = pair_has(pairs, "mode");
    if (use_mode) {
        strcpy(mode, pair_get(pairs, "mode"));
        lex_upper(mode);
        if (!dom_valid_mode(mode)) {
            print_error(ST_BAD_MODE);
            return;
        }
    } else {
        mode[0] = '\0';
    }
    PlanResult result;
    result.legs.items = NULL;
    result.legs.len = 0;
    result.legs.cap = 0;
    srch_plan(ops->registry, src, dst, mode, use_mode, &result);
    if (result.status != ST_OK) {
        print_error(result.status);
        srch_free_plan(&result);
        return;
    }
    met_print_plan(src, dst, result.legs.items, result.legs.len);
    srch_free_plan(&result);
}

static void ops_filter(Ops *ops, const PairMap *pairs) {
    static const char *const optional[5] = {
        "mode", "max_minutes", "min_safety", "sort", "limit"
    };
    StatusCode status = shape(pairs, NULL, 0, optional, 5);
    if (status != ST_OK) {
        print_error(status);
        return;
    }
    FilterResult result;
    result.shown.items = NULL;
    result.shown.len = 0;
    result.shown.cap = 0;
    srch_filter(ops->registry, pairs, &result);
    if (result.status != ST_OK) {
        print_error(result.status);
        srch_free_filter(&result);
        return;
    }
    printf("OK FILTER matched=%zu shown=%zu\n", result.matched,
           result.shown.len);
    for (size_t index = 0; index < result.shown.len; ++index) {
        met_print_route("ROUTE", &result.shown.items[index]);
    }
    met_print_stats(result.shown.items, result.shown.len);
    srch_free_filter(&result);
}

static void ops_rollback(Ops *ops, const PairMap *pairs) {
    static const char *const required[1] = {"version"};
    StatusCode status = shape(pairs, required, 1, NULL, 0);
    if (status != ST_OK) {
        print_error(status);
        return;
    }
    int64_t target = 0;
    if (!lex_parse_uint(pair_get(pairs, "version"), 0, 1000000, &target)) {
        print_error(ST_BOUNDS);
        return;
    }
    status = jrn_restore(ops->registry, &ops->journal, target);
    if (status != ST_OK) {
        print_error(status);
        return;
    }
    printf("OK ROLLBACK version=%" PRId64 " count=%zu\n", target,
           reg_count(ops->registry));
}

void ops_dispatch(Ops *ops, const char *command, const PairMap *pairs) {
    if (strcmp(command, "ADD") == 0) {
        ops_add(ops, pairs);
    } else if (strcmp(command, "UPDATE") == 0) {
        ops_update(ops, pairs);
    } else if (strcmp(command, "REMOVE") == 0) {
        ops_remove(ops, pairs);
    } else if (strcmp(command, "PLAN") == 0) {
        ops_plan(ops, pairs);
    } else if (strcmp(command, "FILTER") == 0) {
        ops_filter(ops, pairs);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(ops, pairs);
    } else {
        printf("ERR COMMAND\n");
    }
}
