#include "common.h"

void jrn_clear(Journal *journal) {
    journal->count = 0;
    memset(journal->entries, 0, sizeof(journal->entries));
}

bool jrn_record(Journal *journal, const char *label, const Registry *registry) {
    if (journal->count >= MAX_HISTORY) return false;
    JournalEntry *entry = &journal->entries[journal->count];
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    entry->state = *registry;
    journal->count++;
    return true;
}

char *jrn_rollback(Journal *journal, Registry *registry, int steps, int *depth) {
    if (journal->count == 0) {
        *depth = 0;
        return "ERR EMPTY";
    }
    if (steps > journal->count) {
        *depth = 0;
        return "ERR RANGE";
    }
    int target = journal->count - steps;
    *registry = journal->entries[target].state;
    journal->count = target;
    *depth = journal->count;
    return NULL;
}
