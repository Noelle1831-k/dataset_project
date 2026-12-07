#include "common.h"

StatusCode ops_register(Registry *registry, JournalLog *journal, const char *id,
                        const char *category, int64_t amount) {
    if (reg_find(registry, id) != NULL) {
        return ST_DUPLICATE;
    }
    DomExpense expense = dom_build(id, category, amount, registry->revision + 1);
    if (!jrn_record(journal, registry) || !reg_add(registry, &expense)) {
        return ST_BAD_ARG;
    }
    registry->revision += 1;
    printf("OK REGISTER id=%s category=%s amount_cents=%" PRId64 " count=%zu\n",
           id, category, amount, reg_active_count(registry));
    return ST_OK;
}

StatusCode ops_update(Registry *registry, JournalLog *journal, const char *id,
                      int64_t amount, const char *category, bool change_category) {
    DomExpense *old = reg_find(registry, id);
    if (old == NULL) {
        return ST_NOT_FOUND;
    }
    const char *next_category = change_category ? category : old->category;
    DomExpense replacement = dom_build(id, next_category, amount, registry->revision + 1);
    if (!jrn_record(journal, registry) || !reg_add(registry, &replacement)) {
        return ST_BAD_ARG;
    }
    registry->revision += 1;
    printf("OK UPDATE id=%s amount_cents=%" PRId64 " category=%s count=%zu\n",
           id, amount, next_category, reg_active_count(registry));
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, JournalLog *journal, const char *id) {
    if (reg_find(registry, id) == NULL) {
        return ST_NOT_FOUND;
    }
    if (!jrn_record(journal, registry) || !reg_remove(registry, id)) {
        return ST_BAD_ARG;
    }
    registry->revision += 1;
    printf("OK REMOVE id=%s count=%zu\n", id, reg_active_count(registry));
    return ST_OK;
}

StatusCode ops_budget(Registry *registry, JournalLog *journal, const char *category, int64_t limit) {
    if (!jrn_record(journal, registry)) {
        return ST_BAD_ARG;
    }
    reg_set_budget(registry, category, limit);
    registry->revision += 1;
    int64_t spend = reg_spend_for(registry, category);
    printf("OK BUDGET category=%s limit_cents=%" PRId64 " spend_cents=%" PRId64
           " over_budget=%d\n", category, limit, spend,
           dom_over_budget(spend, limit) ? 1 : 0);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, JournalLog *journal, int steps) {
    int actual = jrn_rollback(journal, registry, steps);
    printf("ROLLBACK restored=%d rev=%" PRId64 " count=%zu\n",
           actual, registry->revision, reg_active_count(registry));
    return ST_OK;
}
