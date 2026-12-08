#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->depth = 0;
    journal->capacity = 0;
    snprintf(journal->last_op, sizeof(journal->last_op), "%s", "-");
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->depth; index += 1) {
        reg_free_snapshot(&journal->entries[index].snapshot);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

void jrn_record(Journal *journal, Snapshot *snapshot, const char *op,
                const char *ds_id) {
    if (journal->depth == journal->capacity) {
        size_t next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        JournalEntry *grown = (JournalEntry *)realloc(
            journal->entries, next * sizeof(JournalEntry));
        if (grown == NULL) {
            reg_free_snapshot(snapshot);
            return;
        }
        journal->entries = grown;
        journal->capacity = next;
    }
    JournalEntry *entry = &journal->entries[journal->depth];
    entry->snapshot = *snapshot;
    snprintf(entry->op, sizeof(entry->op), "%s", op);
    snprintf(entry->ds_id, sizeof(entry->ds_id), "%s", ds_id);
    journal->depth += 1;
    snapshot->count = 0;
    snprintf(journal->last_op, sizeof(journal->last_op), "%s", op);
}

size_t jrn_depth(const Journal *journal) {
    return journal->depth;
}

const char *jrn_last_op(const Journal *journal) {
    return journal->last_op;
}

size_t jrn_undo(Journal *journal, Registry *registry, size_t count) {
    size_t done = 0;
    while (done < count && journal->depth > 0) {
        JournalEntry *entry = &journal->entries[journal->depth - 1];
        reg_restore(registry, &entry->snapshot);
        reg_free_snapshot(&entry->snapshot);
        journal->depth -= 1;
        done += 1;
    }
    return done;
}
