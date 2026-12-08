#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof(*journal));
}

bool jrn_record(Journal *journal, const char *op, const char *ident,
                bool present, const Timer *before)
{
    JournalEntry *entry;
    if (journal->count >= MAX_JOURNAL) {
        return false;
    }
    entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->op, sizeof(entry->op), "%s", op);
    snprintf(entry->ident, sizeof(entry->ident), "%s", ident);
    entry->present = present;
    if (present) {
        entry->before = *before;
    }
    journal->count += 1;
    return true;
}

int jrn_size(const Journal *journal)
{
    return journal->count;
}

bool jrn_can_take(const Journal *journal, int count)
{
    return count > 0 && count <= journal->count;
}

JournalEntry *jrn_back(Journal *journal, int offset)
{
    if (offset < 1 || offset > journal->count) {
        return NULL;
    }
    return &journal->entries[journal->count - offset];
}

void jrn_drop(Journal *journal, int count)
{
    if (count > 0 && count <= journal->count) {
        journal->count -= count;
    }
}
