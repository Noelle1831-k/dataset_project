#include "common.h"

void jrn_init(Journal *journal) { journal->count = 0; }

void jrn_clear(Journal *journal) { journal->count = 0; }

static void jrn_append(Journal *journal, const JournalEntry *entry) {
    if (journal->count >= MAX_JOURNAL) {
        memmove(&journal->entries[0], &journal->entries[1],
                sizeof(JournalEntry) * (MAX_JOURNAL - 1));
        journal->count = MAX_JOURNAL - 1;
    }
    journal->entries[journal->count] = *entry;
    journal->count += 1;
}

void jrn_record_add(Journal *journal, const char *ident) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.op = JRN_ADD;
    strcpy(entry.ident, ident);
    jrn_append(journal, &entry);
}

void jrn_record_update(Journal *journal, const Asset *prior) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.op = JRN_UPDATE;
    strcpy(entry.ident, prior->ident);
    entry.asset = *prior;
    entry.has_asset = true;
    jrn_append(journal, &entry);
}

void jrn_record_remove(Journal *journal, const Asset *prior) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.op = JRN_REMOVE;
    strcpy(entry.ident, prior->ident);
    entry.asset = *prior;
    entry.has_asset = true;
    jrn_append(journal, &entry);
}

int jrn_pop_last(Journal *journal, int64_t count, JournalEntry *taken) {
    int start;
    int i;
    if (count < 1 || count > journal->count) return 0;
    start = journal->count - (int)count;
    for (i = 0; i < (int)count; ++i) taken[i] = journal->entries[start + i];
    journal->count = start;
    return 1;
}

int64_t jrn_size(const Journal *journal) { return journal->count; }
