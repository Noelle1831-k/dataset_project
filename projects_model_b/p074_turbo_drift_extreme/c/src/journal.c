#include "common.h"

bool jrn_record(Journal *journal, const char *kind, const char *id, const Driver *driver) {
    JournalEntry *entry;
    if (journal->count >= JRN_LIMIT) {
        for (int index = 0; index + 1 < journal->count; index++) {
            journal->items[index] = journal->items[index + 1];
        }
        journal->count--;
    }
    entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->id, sizeof(entry->id), "%s", id);
    entry->existed = driver != NULL;
    if (driver != NULL) {
        entry->before = *driver;
    }
    journal->count++;
    return true;
}

bool jrn_pop(Journal *journal, JournalEntry *output) {
    if (journal->count == 0) {
        return false;
    }
    journal->count--;
    *output = journal->items[journal->count];
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
