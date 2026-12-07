#include "common.h"

Journal *jrn_create(void) {
    Journal *journal = calloc(1, sizeof(Journal));
    return journal;
}

void jrn_destroy(Journal *journal) {
    free(journal);
}

int jrn_record(Journal *journal, const Snapshot *snapshots, int count) {
    if (journal == NULL || journal->count >= MAX_TRANSACTIONS) {
        return journal == NULL ? 0 : journal->count;
    }
    Transaction *transaction = &journal->items[journal->count];
    transaction->count = 0;
    for (int index = 0; index < count && index < MAX_SNAPSHOTS; index++) {
        Snapshot *copy = &transaction->items[transaction->count];
        strcpy(copy->id, snapshots[index].id);
        copy->existed = snapshots[index].existed;
        if (copy->existed) {
            copy->before = dom_clone(&snapshots[index].before);
        }
        transaction->count++;
    }
    journal->count++;
    return journal->count;
}

int jrn_count(const Journal *journal) {
    return journal == NULL ? 0 : journal->count;
}

int jrn_rollback(Journal *journal, int steps, Registry *registry) {
    if (journal == NULL || steps <= 0 || journal->count == 0) {
        return 0;
    }
    int actual = steps < journal->count ? steps : journal->count;
    for (int turn = 0; turn < actual; turn++) {
        Transaction *transaction = &journal->items[journal->count - 1];
        for (int index = transaction->count - 1; index >= 0; index--) {
            Snapshot *snapshot = &transaction->items[index];
            if (snapshot->existed) {
                reg_restore(registry, &snapshot->before);
            } else {
                reg_erase(registry, snapshot->id);
            }
        }
        journal->count--;
    }
    return actual;
}
