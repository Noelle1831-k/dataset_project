#include "common.h"

void jrn_init(JournalLog *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_capture(JournalLog *journal, const Registry *registry,
                 const char *label) {
    int index;
    if (journal->count < JOURNAL_CAP) {
        index = (journal->start + journal->count) % JOURNAL_CAP;
        journal->count += 1;
    } else {
        index = journal->start;
        journal->start = (journal->start + 1) % JOURNAL_CAP;
    }
    JournalEntry *entry = &journal->entries[index];
    memset(entry, 0, sizeof(*entry));
    strncpy(entry->label, label, sizeof(entry->label) - 1);
    reg_export(registry, &entry->snapshot);
}

int jrn_count(const JournalLog *journal) {
    return journal->count;
}

bool jrn_replay(JournalLog *journal, int64_t steps, Snapshot *snapshot) {
    if (steps < 1 || steps > journal->count) {
        return false;
    }
    int index = journal->count - (int)steps;
    int physical = (journal->start + index) % JOURNAL_CAP;
    *snapshot = journal->entries[physical].snapshot;
    journal->count = index;
    return true;
}
