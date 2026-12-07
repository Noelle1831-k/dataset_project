#include "common.h"

void jrn_init(Journal *journal)
{
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
    journal->cursor = 0;
}

static bool journal_reserve(Journal *journal, size_t needed)
{
    Snapshot *replacement;
    size_t capacity = journal->capacity == 0 ? 16 : journal->capacity;
    if (needed <= journal->capacity) {
        return true;
    }
    while (capacity < needed) {
        capacity *= 2;
    }
    replacement = (Snapshot *)realloc(journal->items, capacity * sizeof(Snapshot));
    if (replacement == NULL) {
        return false;
    }
    journal->items = replacement;
    journal->capacity = capacity;
    return true;
}

void jrn_reset(Journal *journal, const Snapshot *snapshot)
{
    if (!journal_reserve(journal, 1)) {
        journal->count = 0;
        return;
    }
    journal->items[0] = *snapshot;
    journal->count = 1;
    journal->cursor = 0;
}

bool jrn_record(Journal *journal, const Snapshot *snapshot)
{
    if (journal->cursor + 1 < journal->count) {
        journal->count = journal->cursor + 1;
    }
    if (!journal_reserve(journal, journal->count + 1)) {
        return false;
    }
    journal->items[journal->count] = *snapshot;
    journal->count += 1;
    journal->cursor = journal->count - 1;
    return true;
}

size_t jrn_available(const Journal *journal)
{
    return journal->cursor;
}

const char *jrn_undo(Journal *journal, size_t steps, Snapshot *out)
{
    if (journal->count == 0) {
        return "EMPTY";
    }
    if (steps == 0 || steps > journal->cursor) {
        return "RANGE";
    }
    journal->cursor -= steps;
    *out = journal->items[journal->cursor];
    return NULL;
}

void jrn_free(Journal *journal)
{
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
    journal->cursor = 0;
}
