#include "common.h"

void jrn_init(JournalLog *journal)
{
    journal->head = 0;
    journal->count = 0;
}

void jrn_record(JournalLog *journal, const char *op, const State *state)
{
    int slot;
    if (journal->count < JOURNAL_LIMIT) {
        slot = (journal->head + journal->count) % JOURNAL_LIMIT;
        journal->count += 1;
    } else {
        slot = journal->head;
        journal->head = (journal->head + 1) % JOURNAL_LIMIT;
    }
    JournalEntry *entry = &journal->entries[slot];
    size_t len = strlen(op);
    if (len >= sizeof(entry->op)) {
        len = sizeof(entry->op) - 1;
    }
    memcpy(entry->op, op, len);
    entry->op[len] = '\0';
    entry->snapshot = *state;
}

bool jrn_rollback(JournalLog *journal, char *op, size_t cap, State *out)
{
    if (journal->count == 0) {
        return false;
    }
    int index = (journal->head + journal->count - 1) % JOURNAL_LIMIT;
    const JournalEntry *entry = &journal->entries[index];
    size_t len = strlen(entry->op);
    if (cap > 0 && len >= cap) {
        len = cap - 1;
    }
    if (cap > 0) {
        memcpy(op, entry->op, len);
        op[len] = '\0';
    }
    *out = entry->snapshot;
    out->undos += 1;
    journal->count -= 1;
    return true;
}

int jrn_depth(const JournalLog *journal)
{
    return journal->count;
}
