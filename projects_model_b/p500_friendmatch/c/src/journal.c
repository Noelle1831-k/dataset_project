#include "common.h"
void jrn_init(Journal *journal) { journal->count = 0; }
void jrn_record(Journal *journal, const char *kind, const char *pid, const Profile *before) {
    if (journal->count >= FM_MAX_JOURNAL) {
        for (int index = 1; index < journal->count; index++) {
            journal->entries[index - 1] = journal->entries[index];
        }
        journal->count--;
    }
    JournalEntry *entry = &journal->entries[journal->count++];
    dom_set_text(entry->kind, sizeof(entry->kind), kind);
    dom_set_text(entry->pid, sizeof(entry->pid), pid);
    entry->has_before = before != NULL;
    if (before != NULL) entry->before = *before;
}
int jrn_depth(const Journal *journal) { return journal->count; }
int jrn_pop(Journal *journal, JournalEntry *out) {
    if (journal->count == 0) return 0;
    *out = journal->entries[--journal->count];
    return 1;
}
