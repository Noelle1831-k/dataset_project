#include "common.h"

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

void ops_set_budget(OperationEngine *engine, const char *period, int64_t limit,
                    Output *output) {
    int64_t previous = 0;
    bool had_value = reg_budget_for(engine->registry, period, &previous);
    jrn_record_budget(engine->journal, period, had_value, previous);
    reg_set_budget(engine->registry, period, limit);
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "OK BUDGET %s %" PRId64, period, limit);
    out_add(output, line);
}

void ops_add(OperationEngine *engine, const Expense *expense, Output *output) {
    if (!dom_invariants_hold(expense)) {
        out_add(output, "ERR RANGE invariant");
        return;
    }
    if (reg_contains(engine->registry, expense->ident)) {
        char line[OUT_LINE_MAX];
        snprintf(line, sizeof(line), "ERR DUPLICATE %" PRId64, expense->ident);
        out_add(output, line);
        return;
    }
    jrn_record_add(engine->journal, expense);
    reg_put(engine->registry, expense);
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "OK ADD %" PRId64, expense->ident);
    out_add(output, line);
}

void ops_update(OperationEngine *engine, int64_t ident, int64_t amount, int64_t day,
                const char *category, int64_t essential, Output *output) {
    const Expense *old = reg_find(engine->registry, ident);
    if (old == NULL) {
        char line[OUT_LINE_MAX];
        snprintf(line, sizeof(line), "ERR NOTFOUND %" PRId64, ident);
        out_add(output, line);
        return;
    }
    Expense candidate;
    dom_make_expense(&candidate, ident, old->period, category, amount, day, essential);
    if (!dom_invariants_hold(&candidate)) {
        out_add(output, "ERR RANGE invariant");
        return;
    }
    jrn_record_update(engine->journal, old);
    reg_put(engine->registry, &candidate);
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "OK UPDATE %" PRId64, ident);
    out_add(output, line);
}

void ops_remove(OperationEngine *engine, int64_t ident, Output *output) {
    const Expense *old = reg_find(engine->registry, ident);
    if (old == NULL) {
        char line[OUT_LINE_MAX];
        snprintf(line, sizeof(line), "ERR NOTFOUND %" PRId64, ident);
        out_add(output, line);
        return;
    }
    jrn_record_remove(engine->journal, old);
    reg_drop(engine->registry, ident);
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "OK REMOVE %" PRId64, ident);
    out_add(output, line);
}
