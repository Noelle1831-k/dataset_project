#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
    journal->serial = 0;
}

void jrn_record(Journal *journal, const char *action, RegistrySnapshot *snap) {
    if (journal->count >= journal->capacity) {
        int capacity = journal->capacity ? journal->capacity * 2 : 16;
        JournalEntry *items = (JournalEntry *)realloc(journal->items,
                                                      (size_t)capacity * sizeof(JournalEntry));
        if (items == NULL) {
            reg_snapshot_clear(snap);
            return;
        }
        journal->items = items;
        journal->capacity = capacity;
    }
    JournalEntry *entry = &journal->items[journal->count];
    journal->serial++;
    entry->seq = journal->serial;
    snprintf(entry->action, sizeof(entry->action), "%s", action);
    entry->snap = *snap;
    snap->items = NULL;
    journal->count++;
}

bool jrn_rollback(Journal *journal, Registry *reg, Output *out) {
    if (journal->count == 0) {
        out_error(out, ST_EMPTY);
        return false;
    }
    JournalEntry *entry = &journal->items[journal->count - 1];
    reg_restore(reg, &entry->snap);
    journal->count--;
    snprintf(out->lines[0], OUT_LINE_LEN, "OK ROLLBACK seq=%d action=%s",
             entry->seq, entry->action);
    out->count = 1;
    return true;
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->count; ++i) reg_snapshot_clear(&journal->items[i].snap);
    free(journal->items);
    jrn_init(journal);
}
