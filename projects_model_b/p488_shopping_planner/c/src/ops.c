#include "common.h"

StatusCode ops_add(Registry *registry, Journal *journal, const Fields *fields,
                   TextBuffer *out) {
    Item item;
    StatusCode status = dom_build(fields, &item);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(registry, item.id) >= 0) {
        return ST_DUP;
    }
    status = jrn_record(journal, registry);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(registry, &item);
    if (status != ST_OK) {
        return status;
    }
    met_emitf(out, "OK ADD id=%s size=%zu\n", item.id, reg_size(registry));
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const Fields *fields,
                      TextBuffer *out) {
    static const char *const allowed[] = {"id", "qty", "cents", "priority"};
    const char *id;
    Item current;
    Item changed;
    int at;
    StatusCode status = lex_allowed(fields, allowed, 4);
    if (status != ST_OK) {
        return status;
    }
    status = dom_require_id(fields, &id);
    if (status != ST_OK) {
        return status;
    }
    at = reg_find(registry, id);
    if (at < 0) {
        return ST_NOT_FOUND;
    }
    current = registry->rows[at];
    status = dom_update(&current, fields, &changed);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(journal, registry);
    if (status != ST_OK) {
        return status;
    }
    status = reg_put(registry, &changed);
    if (status != ST_OK) {
        return status;
    }
    met_emitf(out, "OK UPDATE id=%s size=%zu\n", id, reg_size(registry));
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const Fields *fields,
                      TextBuffer *out) {
    static const char *const allowed[] = {"id"};
    const char *id;
    StatusCode status = lex_allowed(fields, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    status = dom_require_id(fields, &id);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(registry, id) < 0) {
        return ST_NOT_FOUND;
    }
    status = jrn_record(journal, registry);
    if (status != ST_OK) {
        return status;
    }
    status = reg_remove(registry, id);
    if (status != ST_OK) {
        return status;
    }
    met_emitf(out, "OK REMOVE id=%s size=%zu\n", id, reg_size(registry));
    return ST_OK;
}

StatusCode ops_plan(Registry *registry, const Fields *fields, TextBuffer *out) {
    static const char *const allowed[] = {"budget"};
    int64_t budget;
    PlanResult plan;
    char ids[8192];
    size_t used = 0;
    StatusCode status = lex_allowed(fields, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(fields, "budget", 0, &budget);
    if (status != ST_OK || budget < 0 || budget > 1000000) {
        return ST_BAD_ARG;
    }
    status = srch_plan(registry, budget, &plan);
    if (status != ST_OK) {
        return status;
    }
    ids[0] = '\0';
    for (size_t index = 0; index < plan.count; index++) {
        int written = snprintf(ids + used, sizeof(ids) - used, "%s%s",
                               index == 0 ? "" : ",", plan.selected[index].id);
        if (written < 0 || (size_t)written >= sizeof(ids) - used) {
            break;
        }
        used += (size_t)written;
    }
    if (plan.count == 0) {
        strcpy(ids, "-");
    }
    met_emitf(out, "PLAN count=%zu spend=%" PRId64 " value=%" PRId64
              " ids=%s\n", plan.count, plan.spend, plan.value, ids);
    srch_free_plan(&plan);
    return ST_OK;
}

StatusCode ops_filter(Registry *registry, const Fields *fields, TextBuffer *out) {
    static const char *const allowed[] = {"cat", "minp", "maxp"};
    const char *cat = NULL;
    int64_t low;
    int64_t high;
    ItemList list;
    StatusCode status = lex_allowed(fields, allowed, 3);
    if (status != ST_OK) {
        return status;
    }
    if (lex_has(fields, "cat")) {
        status = lex_field(fields, "cat", &cat);
        if (status != ST_OK) {
            return status;
        }
    }
    status = lex_int(fields, "minp", 0, &low);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(fields, "maxp", 100, &high);
    if (status != ST_OK || low < 0 || high > 100 || low > high) {
        return ST_BAD_ARG;
    }
    status = srch_filter(registry, cat, low, high, &list);
    if (status != ST_OK) {
        return status;
    }
    met_filter(out, &list);
    srch_free_list(&list);
    return ST_OK;
}

StatusCode ops_report(Registry *registry, TextBuffer *out) {
    met_report(out, registry);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const Fields *fields,
                        TextBuffer *out) {
    static const char *const allowed[] = {"steps"};
    int64_t steps;
    int applied = 0;
    StatusCode status = lex_allowed(fields, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(fields, "steps", 1, &steps);
    if (status != ST_OK || steps < 1 || steps > 32) {
        return ST_BAD_ARG;
    }
    status = jrn_rollback(journal, registry, steps, &applied);
    if (status != ST_OK) {
        return status;
    }
    met_emitf(out, "ROLLBACK steps=%d size=%zu\n", applied, jrn_size(journal));
    return ST_OK;
}
