#include "common.h"

static void push_entry(Journal *journal, const JournalEntry *entry) {
    if (journal->length >= JRN_MAX) {
        memmove(&journal->entries[0], &journal->entries[1],
                (size_t)(JRN_MAX - 1) * sizeof(JournalEntry));
        --journal->length;
    }
    journal->entries[journal->length] = *entry;
    ++journal->length;
}

void jrn_clear(Journal *journal) {
    journal->length = 0;
}

void jrn_record_add(Journal *journal, const char *tid) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JR_ADD;
    strncpy(entry.tid, tid, MAX_TID - 1);
    push_entry(journal, &entry);
}

void jrn_record_progress(Journal *journal, const char *tid, int64_t previous) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JR_PROGRESS;
    entry.previous = previous;
    strncpy(entry.tid, tid, MAX_TID - 1);
    push_entry(journal, &entry);
}

void jrn_record_remove(Journal *journal, const Task *task, int index) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JR_REMOVE;
    entry.index = index;
    dom_copy(&entry.task, task);
    push_entry(journal, &entry);
}

void jrn_rollback(Registry *registry, Journal *journal, int64_t steps) {
    int64_t count;
    for (count = 0; count < steps; ++count) {
        JournalEntry entry = journal->entries[journal->length - 1];
        --journal->length;
        if (entry.kind == JR_ADD) {
            Task *task = reg_find(registry, entry.tid);
            if (task != NULL) {
                reg_remove(registry, task);
            }
        } else if (entry.kind == JR_PROGRESS) {
            Task *task = reg_find(registry, entry.tid);
            if (task != NULL) {
                task->progress = entry.previous;
            }
        } else {
            reg_insert(registry, entry.index, &entry.task);
        }
    }
}
