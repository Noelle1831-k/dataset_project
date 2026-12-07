#include "common.h"

bool jrn_init(Journal *journal) {
    journal->count = 0;
    journal->capacity = 16;
    journal->items = (JournalEntry *)malloc(journal->capacity * sizeof(JournalEntry));
    return journal->items != NULL;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

bool jrn_record(Journal *journal, JournalKind kind, const char *id,
                i64 value, const Budget *snapshot) {
    JournalEntry *entry;
    if (journal->count == journal->capacity) {
        size_t next = journal->capacity * 2;
        JournalEntry *grown = (JournalEntry *)realloc(journal->items,
                                                      next * sizeof(JournalEntry));
        if (grown == NULL) {
            return false;
        }
        journal->items = grown;
        journal->capacity = next;
    }
    entry = &journal->items[journal->count];
    entry->kind = kind;
    snprintf(entry->id, sizeof(entry->id), "%s", id);
    entry->value = value;
    entry->has_snapshot = snapshot != NULL;
    if (snapshot != NULL) {
        entry->snapshot = *snapshot;
    }
    journal->count++;
    return true;
}

size_t jrn_remaining(const Journal *journal) {
    return journal->count;
}

bool jrn_rollback(Registry *registry, Journal *journal, i64 count,
                  StatusCode *status) {
    if (count <= 0) {
        *status = ST_BAD_ARG;
        return false;
    }
    if (journal->count == 0) {
        *status = ST_EMPTY;
        return false;
    }
    if ((size_t)count > journal->count) {
        *status = ST_RANGE;
        return false;
    }
    for (i64 step = 0; step < count; step++) {
        JournalEntry patch = journal->items[journal->count - 1];
        Budget *budget;
        journal->count--;
        budget = reg_get(registry, patch.id);
        if (patch.kind == JK_CREATE) {
            reg_erase(registry, patch.id);
        } else if (patch.kind == JK_SPEND && budget != NULL) {
            budget->spent = budget->spent > patch.value ? budget->spent - patch.value : 0;
        } else if (patch.kind == JK_UPDATE && budget != NULL) {
            budget->limit = patch.value;
        } else if (patch.kind == JK_REMOVE && patch.has_snapshot) {
            reg_restore(registry, &patch.snapshot);
        }
    }
    return true;
}
