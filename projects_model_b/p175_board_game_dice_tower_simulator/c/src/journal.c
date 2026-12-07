#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof(*journal));
}

void jrn_clear(Journal *journal)
{
    journal->count = 0;
}

bool jrn_record(Journal *journal, const DomRoll *roll)
{
    if (journal->count == journal->capacity) {
        size_t next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        DomRoll *grown = realloc(journal->entries, next * sizeof(DomRoll));
        if (grown == NULL) {
            return false;
        }
        journal->entries = grown;
        journal->capacity = next;
    }
    journal->entries[journal->count++] = *roll;
    return true;
}

bool jrn_undo(Journal *journal, DomRoll *roll)
{
    if (journal->count == 0) {
        return false;
    }
    *roll = journal->entries[--journal->count];
    return true;
}

size_t jrn_depth(const Journal *journal)
{
    return journal->count;
}

const DomRoll *jrn_last(const Journal *journal)
{
    return journal->count == 0 ? NULL : &journal->entries[journal->count - 1];
}

bool jrn_replay(Journal *journal, Registry *registry)
{
    if (!reg_reset(registry, &registry->config)) {
        return false;
    }
    for (size_t i = 0; i < journal->count; i++) {
        if (!reg_add_roll(registry, &journal->entries[i])) {
            return false;
        }
    }
    return true;
}

void jrn_dispose(Journal *journal)
{
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
