#include "common.h"

void jrn_init(Journal *journal)
{
    if (journal != NULL) {
        journal->depth = 0;
    }
}

void jrn_record_add(Journal *journal, const char *id)
{
    JournalEntry *entry;

    if (journal == NULL || id == NULL || journal->depth >= JRN_CAP) {
        return;
    }
    entry = &journal->entries[journal->depth];
    entry->kind = JRN_ADDED;
    memset(entry->id, 0, sizeof(entry->id));
    memcpy(entry->id, id, strlen(id) + 1);
    journal->depth++;
}

void jrn_record_restore(Journal *journal, const Ninja *before)
{
    JournalEntry *entry;

    if (journal == NULL || before == NULL || journal->depth >= JRN_CAP) {
        return;
    }
    entry = &journal->entries[journal->depth];
    entry->kind = JRN_RESTORE;
    memset(entry->id, 0, sizeof(entry->id));
    memcpy(entry->id, before->id, strlen(before->id) + 1);
    entry->before = *before;
    journal->depth++;
}

size_t jrn_depth(const Journal *journal)
{
    return journal == NULL ? 0 : journal->depth;
}

Status jrn_rollback(Journal *journal, Registry *reg, int64_t steps, int64_t *done)
{
    int64_t replayed;

    if (journal == NULL || reg == NULL) {
        return ST_EMPTY;
    }
    if (journal->depth == 0) {
        return ST_EMPTY;
    }
    if (steps > (int64_t)journal->depth) {
        return ST_RANGE;
    }
    for (replayed = 0; replayed < steps; replayed++) {
        JournalEntry entry = journal->entries[journal->depth - 1];
        journal->depth--;
        if (entry.kind == JRN_ADDED) {
            reg_remove(reg, entry.id);
        } else {
            reg_put(reg, &entry.before);
        }
    }
    if (done != NULL) {
        *done = steps;
    }
    return ST_OK;
}
