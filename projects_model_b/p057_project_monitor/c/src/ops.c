#include "common.h"

bool ops_register(Registry *registry, Journal *journal, const TokenList *args,
                  const char **err) {
    if (args->count != 3) {
        *err = "SYNTAX";
        return false;
    }
    char ident[ID_BUF];
    int64_t budget;
    int64_t deadline;
    if (!lex_id(args->items[0], ident, err) ||
        !lex_int(args->items[1], 1, BUDGET_MAX, &budget, err) ||
        !lex_int(args->items[2], 0, DEADLINE_MAX, &deadline, err)) {
        return false;
    }
    if (reg_find(registry, ident) >= 0) {
        *err = "EXISTS";
        return false;
    }
    Project project = dom_build(ident, budget, deadline);
    if (!reg_add(registry, &project, err) ||
        !jrn_record_register(journal, ident, err)) {
        return false;
    }
    printf("OK REGISTER id=%s status=%s\n", ident, dom_status(&project));
    return true;
}

bool ops_update(Registry *registry, Journal *journal, const TokenList *args,
                const char **err) {
    if (args->count != 3) {
        *err = "SYNTAX";
        return false;
    }
    char ident[ID_BUF];
    int64_t progress_delta;
    int64_t spend_delta;
    if (!lex_id(args->items[0], ident, err) ||
        !lex_int(args->items[1], -10000, 10000, &progress_delta, err) ||
        !lex_int(args->items[2], -BUDGET_MAX, BUDGET_MAX, &spend_delta, err)) {
        return false;
    }
    Project *project = reg_get(registry, ident);
    if (project == NULL) {
        *err = "NOT_FOUND";
        return false;
    }
    if (!jrn_record_snapshot(journal, 1, project, err)) {
        return false;
    }
    Project updated = dom_apply_update(project, progress_delta, spend_delta);
    if (!reg_restore(registry, &updated, err)) {
        return false;
    }
    printf("OK UPDATE id=%s progress=%" PRId64 " spent=%" PRId64
           " status=%s risk=%" PRId64 "\n", ident, updated.progress,
           updated.spent, dom_status(&updated), dom_risk(&updated));
    return true;
}

bool ops_remove(Registry *registry, Journal *journal, const TokenList *args,
                const char **err) {
    if (args->count != 1) {
        *err = "SYNTAX";
        return false;
    }
    char ident[ID_BUF];
    if (!lex_id(args->items[0], ident, err)) {
        return false;
    }
    Project project;
    if (!reg_remove(registry, ident, &project, err)) {
        return false;
    }
    if (!jrn_record_snapshot(journal, 2, &project, err)) {
        return false;
    }
    printf("OK REMOVE id=%s\n", ident);
    return true;
}

bool ops_rollback(Registry *registry, Journal *journal, const TokenList *args,
                  const char **err) {
    if (args->count != 1) {
        *err = "SYNTAX";
        return false;
    }
    int64_t steps;
    if (!lex_int(args->items[0], 1, 100000, &steps, err)) {
        return false;
    }
    if (steps > jrn_remaining(journal)) {
        *err = "HISTORY";
        return false;
    }
    int64_t done = 0;
    while (done < steps) {
        JournalEntry entry;
        if (!jrn_pop(journal, &entry)) {
            *err = "EMPTY";
            return false;
        }
        if (entry.kind == 0) {
            Project discarded;
            if (reg_find(registry, entry.ident) >= 0) {
                reg_remove(registry, entry.ident, &discarded, err);
            }
        } else {
            reg_restore(registry, &entry.project, err);
        }
        done++;
    }
    printf("OK ROLLBACK steps=%" PRId64 " journal=%d count=%d\n", steps,
           jrn_remaining(journal), registry->count);
    return true;
}
