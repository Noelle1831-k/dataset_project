#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->entries = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(JournalLog *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->len = 0;
    journal->cap = 0;
}

bool jrn_capture(JournalLog *journal, const char *kind, const char *ident,
                 const Record *previous) {
    JournalEntry entry;
    if (journal->len == journal->cap) {
        size_t next = journal->cap == 0 ? 8 : journal->cap * 2;
        JournalEntry *grown = (JournalEntry *)realloc(
            journal->entries, next * sizeof(JournalEntry));
        if (grown == NULL) {
            err_set(ST_INTERNAL, "INTERNAL");
            return false;
        }
        journal->entries = grown;
        journal->cap = next;
    }
    memset(&entry, 0, sizeof(entry));
    strncpy(entry.kind, kind, sizeof(entry.kind) - 1);
    strcpy(entry.ident, ident);
    entry.had_previous = previous != NULL;
    if (previous != NULL) {
        entry.previous = *previous;
    }
    journal->entries[journal->len] = entry;
    journal->len += 1;
    return true;
}

size_t jrn_size(const JournalLog *journal) {
    return journal->len;
}

bool jrn_rollback(JournalLog *journal, Registry *registry, int64_t steps,
                  int64_t *done_out) {
    int64_t done = 0;
    if (steps < 1 || (size_t)steps > journal->len) {
        err_set(ST_EMPTY, "EMPTY");
        return false;
    }
    while (done < steps) {
        JournalEntry entry = journal->entries[journal->len - 1];
        journal->len -= 1;
        if (entry.had_previous) {
            if (!reg_put(registry, &entry.previous)) {
                return false;
            }
        } else {
            reg_erase(registry, entry.ident);
        }
        done += 1;
    }
    *done_out = done;
    return true;
}
