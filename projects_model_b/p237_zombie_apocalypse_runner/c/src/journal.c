#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, const char *label, const Snapshot *snapshot) {
    if (journal->count >= JOURNAL_LIMIT) {
        memmove(&journal->entries[0], &journal->entries[1],
                sizeof(JournalEntry) * (size_t)(JOURNAL_LIMIT - 1));
        journal->count = JOURNAL_LIMIT - 1;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    entry->snapshot = *snapshot;
    journal->count += 1;
}

bool jrn_can_rollback(const Journal *journal, int64_t steps) {
    return steps >= 1 && steps <= (int64_t)journal->count;
}

bool jrn_rollback(Journal *journal, int64_t steps, Snapshot *state) {
    if (!jrn_can_rollback(journal, steps)) {
        return false;
    }
    for (int64_t index = 0; index < steps; ++index) {
        journal->count -= 1;
        *state = journal->entries[journal->count].snapshot;
    }
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
