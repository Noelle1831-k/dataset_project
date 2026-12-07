#include "common.h"

void jrn_init(Journal *journal)
{
    journal->count = 0;
}

void jrn_record(Journal *journal, const char *op, const char *eid, const Workspace *prev)
{
    if (journal->count >= JRN_MAX_ENTRIES) {
        for (int index = 0; index + 1 < journal->count; index++) {
            journal->items[index] = journal->items[index + 1];
        }
        journal->count--;
    }
    JournalEntry *entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->op, sizeof(entry->op), "%s", op);
    snprintf(entry->eid, sizeof(entry->eid), "%s", eid);
    if (prev != NULL) {
        entry->has_prev = true;
        entry->prev = *prev;
    }
    journal->count++;
}

bool jrn_pop(Journal *journal, JournalEntry *out)
{
    if (journal->count <= 0) {
        return false;
    }
    journal->count--;
    *out = journal->items[journal->count];
    return true;
}

int jrn_size(const Journal *journal)
{
    return journal->count;
}

const char *jrn_last_op(const Journal *journal)
{
    if (journal->count <= 0) {
        return "NONE";
    }
    return journal->items[journal->count - 1].op;
}
