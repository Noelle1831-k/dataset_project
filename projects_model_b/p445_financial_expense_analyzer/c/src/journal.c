#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_record(Journal *journal, const Snapshot *snapshot) {
    if (journal->count < MAX_JOURNAL) {
        journal->items[journal->count] = *snapshot;
        journal->count += 1;
    }
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

static void jrn_apply_one(const Snapshot *snapshot, Registry *registry) {
    if (strcmp(snapshot->action, "REGISTER") == 0) {
        Expense ignored;
        reg_remove(registry, snapshot->ident, &ignored);
    } else if (strcmp(snapshot->action, "UPDATE") == 0) {
        reg_update(registry, snapshot->ident, snapshot->amount, snapshot->day);
    } else if (strcmp(snapshot->action, "REMOVE") == 0) {
        Expense restored;
        snprintf(restored.ident, sizeof(restored.ident), "%s", snapshot->ident);
        snprintf(restored.category, sizeof(restored.category), "%s", snapshot->category);
        restored.amount = snapshot->amount;
        restored.day = snapshot->day;
        reg_restore(registry, &restored);
    } else if (strcmp(snapshot->action, "BUDGET") == 0) {
        if (snapshot->had_budget) {
            reg_set_budget(registry, snapshot->category, snapshot->limit_cents);
        } else {
            reg_drop_budget(registry, snapshot->category);
        }
    }
}

int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    int64_t applied = 0;
    while (applied < steps && journal->count > 0) {
        Snapshot snapshot = journal->items[journal->count - 1];
        journal->count -= 1;
        jrn_apply_one(&snapshot, registry);
        applied += 1;
    }
    return applied;
}
