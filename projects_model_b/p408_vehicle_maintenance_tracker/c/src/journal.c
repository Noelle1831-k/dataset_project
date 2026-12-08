#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

bool jrn_can_record(const Journal *journal) {
    return journal->count < JOURNAL_LIMIT;
}

StatusCode jrn_record_register(Journal *journal, const char *id) {
    if (!jrn_can_record(journal)) {
        return ST_CAPACITY;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    entry->kind = 1;
    strncpy(entry->id, id, ID_LEN - 1);
    entry->id[ID_LEN - 1] = '\0';
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_record_service(Journal *journal, const Vehicle *snapshot) {
    if (!jrn_can_record(journal)) {
        return ST_CAPACITY;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    entry->kind = 2;
    strncpy(entry->id, snapshot->id, ID_LEN - 1);
    entry->id[ID_LEN - 1] = '\0';
    entry->snapshot = *snapshot;
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps, int *reverted) {
    if (steps < 1 || steps > journal->count) {
        return ST_RANGE;
    }
    int undone = 0;
    while (undone < steps) {
        journal->count -= 1;
        JournalEntry *entry = &journal->entries[journal->count];
        if (entry->kind == 1) {
            reg_remove(registry, entry->id);
        } else {
            reg_replace(registry, &entry->snapshot);
        }
        undone += 1;
    }
    *reverted = undone;
    return ST_OK;
}
