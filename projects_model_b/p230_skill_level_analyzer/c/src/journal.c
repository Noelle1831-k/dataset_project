#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
    journal->limit = MAX_JOURNAL;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

void jrn_record(Journal *journal, const Registry *registry, const char *label) {
    if (journal->count >= journal->limit) {
        for (int i = 1; i < journal->count; i++) {
            journal->entries[i - 1] = journal->entries[i];
        }
        journal->count -= 1;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    reg_snapshot(registry, &entry->state);
    journal->count += 1;
}

bool jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    if (steps < 1 || steps > journal->count) {
        return false;
    }
    int pivot = journal->count - (int)steps;
    reg_restore(registry, &journal->entries[pivot].state);
    journal->count = pivot;
    return true;
}
