#include "common.h"

void jrn_init(Journal *journal)
{
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal)
{
    int index;
    for (index = 0; index < journal->len; ++index) {
        state_free(&journal->items[index].state);
    }
    free(journal->items);
    jrn_init(journal);
}

static bool reserve(Journal *journal, int needed)
{
    JournalEntry *grown;
    int capacity;
    if (needed <= journal->cap) {
        return true;
    }
    capacity = journal->cap == 0 ? 16 : journal->cap * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (JournalEntry *)realloc(journal->items, (size_t)capacity * sizeof(JournalEntry));
    if (grown == NULL) {
        return false;
    }
    journal->items = grown;
    journal->cap = capacity;
    return true;
}

bool jrn_record(Journal *journal, const char *action, const Registry *registry)
{
    JournalEntry *entry;
    if (!reserve(journal, journal->len + 1)) {
        return false;
    }
    entry = &journal->items[journal->len];
    memset(entry, 0, sizeof(JournalEntry));
    entry->sequence = journal->len + 1;
    strncpy(entry->action, action, sizeof(entry->action) - 1);
    if (!reg_snapshot(registry, &entry->state)) {
        return false;
    }
    journal->len++;
    return true;
}

int jrn_depth(const Journal *journal)
{
    return journal->len;
}

StatusCode jrn_undo(Journal *journal, int steps, Registry *registry, int *revision)
{
    int target;
    int index;
    if (steps <= 0 || steps > journal->len) {
        *revision = journal->len;
        return ST_EMPTY;
    }
    target = journal->len - steps;
    reg_restore(registry, &journal->items[target].state);
    for (index = target; index < journal->len; ++index) {
        state_free(&journal->items[index].state);
    }
    journal->len = target;
    *revision = target;
    return ST_OK;
}
