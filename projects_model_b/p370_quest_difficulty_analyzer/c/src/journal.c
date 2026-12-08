#include "common.h"

void jrn_init(Journal *journal)
{
    journal->size = 0;
}

StatusCode jrn_record(Journal *journal, const char *kind,
                      const Quest *before, const Quest *after)
{
    if (journal->size >= MAX_JOURNAL) {
        return ST_BAD_ARG;
    }
    Transaction *transaction = &journal->items[journal->size++];
    memset(transaction, 0, sizeof(*transaction));
    strncpy(transaction->kind, kind, sizeof(transaction->kind) - 1);
    if (before != NULL) {
        transaction->has_before = true;
        transaction->before = *before;
    }
    if (after != NULL) {
        transaction->has_after = true;
        transaction->after = *after;
    }
    return ST_OK;
}

int jrn_rollback(Journal *journal, Registry *registry, int limit)
{
    int steps = limit < journal->size ? limit : journal->size;
    for (int offset = 0; offset < steps; ++offset) {
        Transaction *transaction = &journal->items[journal->size - 1 - offset];
        if (strcmp(transaction->kind, "register") == 0) {
            int index = transaction->has_after
                            ? reg_find(registry, transaction->after.id)
                            : -1;
            if (index >= 0) {
                Quest discarded;
                reg_remove(registry, index, &discarded);
            }
        } else if (transaction->has_before) {
            reg_restore(registry, &transaction->before);
        }
    }
    journal->size -= steps;
    return steps;
}

int jrn_size(const Journal *journal)
{
    return journal->size;
}
