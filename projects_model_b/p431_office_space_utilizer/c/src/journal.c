#include "common.h"

void jrn_init(JournalLog *journal) {
    memset(journal, 0, sizeof(*journal));
}

StatusCode jrn_record(JournalLog *journal, const char *wid,
                      const Workspace *before, const char *action) {
    if (journal->count >= MAX_JOURNAL) {
        return ST_CAPACITY;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->wid, sizeof(entry->wid), "%s", wid);
    snprintf(entry->action, sizeof(entry->action), "%s", action);
    entry->has_before = before != NULL;
    if (before != NULL) {
        entry->before = *before;
    }
    journal->count++;
    return ST_OK;
}

int jrn_remaining(const JournalLog *journal) {
    return journal->count;
}

StatusCode jrn_pop(JournalLog *journal, JournalEntry *out) {
    if (journal->count <= 0) {
        return ST_EMPTY;
    }
    journal->count--;
    *out = journal->entries[journal->count];
    return ST_OK;
}

int jrn_tail(const JournalLog *journal, JournalEntry *out, int capacity) {
    int available = journal->count < capacity ? journal->count : capacity;
    int start = journal->count - available;
    for (int index = 0; index < available; index++) {
        out[index] = journal->entries[start + index];
    }
    return available;
}

void jrn_clear(JournalLog *journal) {
    journal->count = 0;
}
