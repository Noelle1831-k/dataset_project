#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, int run_id, const Saved *saved) {
    if (journal->count >= MAX_HISTORY) {
        int write = 0;
        for (int index = 0; index < journal->count; ++index) {
            if (journal->entries[index].active != 0) {
                journal->entries[write] = journal->entries[index];
                write += 1;
            }
        }
        journal->count = write;
        if (journal->count >= MAX_HISTORY) {
            return;
        }
    }
    journal->entries[journal->count].run_id = run_id;
    journal->entries[journal->count].active = 1;
    journal->entries[journal->count].saved = *saved;
    journal->count += 1;
}

int jrn_depth(const Journal *journal, int run_id) {
    int depth = 0;
    int index;
    for (index = 0; index < journal->count; ++index) {
        const JournalEntry *entry = &journal->entries[index];
        if (entry->active != 0 && entry->run_id == run_id) {
            depth += 1;
        }
    }
    return depth;
}

bool jrn_can_revert(const Journal *journal, int run_id, int count) {
    return count >= 1 && jrn_depth(journal, run_id) >= count;
}

int jrn_revert(Journal *journal, int run_id, int count, Saved *out, int cap) {
    int reverted = 0;
    int index;
    for (index = journal->count - 1; index >= 0 && reverted < count && reverted < cap; --index) {
        JournalEntry *entry = &journal->entries[index];
        if (entry->active != 0 && entry->run_id == run_id) {
            out[reverted] = entry->saved;
            entry->active = 0;
            reverted += 1;
        }
    }
    return reverted;
}
