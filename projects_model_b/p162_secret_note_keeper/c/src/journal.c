#include "common.h"

static bool ensure_entry_capacity(Journal *journal)
{
    if (journal->count < journal->cap) {
        return true;
    }
    size_t next = journal->cap == 0 ? 16 : journal->cap * 2;
    JournalEntry *grown = realloc(journal->items, next * sizeof(JournalEntry));
    if (grown == NULL) {
        return false;
    }
    journal->items = grown;
    journal->cap = next;
    return true;
}

void jrn_init(Journal *journal)
{
    journal->items = NULL;
    journal->count = 0;
    journal->cap = 0;
}

void jrn_destroy(Journal *journal)
{
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->cap = 0;
}

void jrn_record(Journal *journal, JournalKind kind, const Note *note)
{
    if (!ensure_entry_capacity(journal)) {
        return;
    }
    journal->items[journal->count].kind = kind;
    journal->items[journal->count].note = *note;
    ++journal->count;
}

size_t jrn_size(const Journal *journal)
{
    return journal->count;
}

bool jrn_can_replay(const Journal *journal, int steps)
{
    return steps > 0 && (size_t)steps <= journal->count;
}

bool jrn_pop(Journal *journal, JournalEntry *entry)
{
    if (journal->count == 0) {
        return false;
    }
    --journal->count;
    *entry = journal->items[journal->count];
    return true;
}
