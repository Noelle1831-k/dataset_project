#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

static void jrn_push(Journal *journal, JournalKind kind, const Item *item) {
    if (journal->count >= DOM_CAPACITY) {
        for (int index = 0; index + 1 < journal->count; ++index) {
            journal->entries[index] = journal->entries[index + 1];
        }
        journal->count = DOM_CAPACITY - 1;
    }
    journal->entries[journal->count].kind = kind;
    journal->entries[journal->count].snapshot = *item;
    journal->count += 1;
}

void jrn_create(Journal *journal, const Item *item) {
    jrn_push(journal, JRN_CREATE, item);
}

void jrn_update(Journal *journal, const Item *before) {
    jrn_push(journal, JRN_UPDATE, before);
}

void jrn_remove(Journal *journal, const Item *item) {
    jrn_push(journal, JRN_REMOVE, item);
}

StatusCode jrn_revert(Journal *journal, Registry *reg, int64_t count, int64_t *applied) {
    if (count < 1 || count > (int64_t)journal->count) return ST_NO_HISTORY;
    int64_t done = 0;
    while (done < count) {
        JournalEntry *entry = &journal->entries[journal->count - 1];
        if (entry->kind == JRN_CREATE) {
            reg_remove(reg, entry->snapshot.id);
        } else {
            reg_insert(reg, &entry->snapshot);
        }
        journal->count -= 1;
        done += 1;
    }
    *applied = done;
    return ST_OK;
}
