#include "common.h"

void jrn_record(Journal *journal, const char *action, const char *story_id,
                const Story *before, bool has_before, const Story *after) {
    if (journal->count >= MAX_HISTORY) {
        for (int i = 0; i + 1 < journal->count; i++) {
            journal->entries[i] = journal->entries[i + 1];
        }
        journal->count = MAX_HISTORY - 1;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    strcpy(entry->action, action);
    strcpy(entry->story_id, story_id);
    entry->before = *before;
    entry->after = *after;
    entry->has_before = has_before;
    journal->count++;
}

bool jrn_undo(Journal *journal, Registry *registry, int64_t count) {
    if (count < 1 || count > journal->count) return false;
    for (int64_t i = 0; i < count; i++) {
        JournalEntry *entry = &journal->entries[journal->count - 1];
        journal->count--;
        if (entry->has_before) {
            reg_restore(registry, &entry->before);
        } else {
            Story removed;
            reg_remove(registry, entry->story_id, &removed);
        }
    }
    return true;
}
