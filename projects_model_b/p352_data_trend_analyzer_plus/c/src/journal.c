#include "common.h"

static void journal_push(Journal *journal, JournalKind kind, const char *id,
                         int point, int64_t old_value) {
    JournalEntry *entry;
    if (journal->count >= (size_t)JOURNAL_CAP) {
        return;
    }
    entry = &journal->items[journal->count];
    entry->kind = kind;
    snprintf(entry->id, sizeof(entry->id), "%s", id);
    entry->point = point;
    entry->old_value = old_value;
    journal->count += 1;
}

void jrn_record_register(Journal *journal, const char *id) {
    journal_push(journal, J_REGISTER, id, -1, 0);
}

void jrn_record_ingest(Journal *journal, const char *id) {
    journal_push(journal, J_INGEST, id, -1, 0);
}

void jrn_record_revise(Journal *journal, const char *id, int point,
                       int64_t old_value) {
    journal_push(journal, J_REVISE, id, point, old_value);
}

size_t jrn_size(const Journal *journal) {
    return journal->count;
}

size_t jrn_undo(Journal *journal, Registry *registry, size_t steps) {
    size_t undone = 0;
    while (undone < steps && journal->count > 0) {
        JournalEntry entry = journal->items[journal->count - 1];
        Series *series = reg_find(registry, entry.id);
        journal->count -= 1;
        if (entry.kind == J_REGISTER) {
            (void)reg_remove(registry, entry.id);
        } else if (entry.kind == J_INGEST && series != NULL) {
            if (series->n > 0) {
                series->n -= 1;
            }
        } else if (entry.kind == J_REVISE && series != NULL) {
            if (entry.point >= 0 && (size_t)entry.point < series->n) {
                series->values[entry.point] = entry.old_value;
            }
        }
        undone += 1;
    }
    return undone;
}
