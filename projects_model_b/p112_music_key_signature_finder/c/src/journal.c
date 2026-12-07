#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof(*journal));
}

StatusCode jrn_record(Journal *journal, const char *kind, const Track *prior,
                      bool existed, int64_t revision, const char *id)
{
    JournalEntry *entry;
    if (journal->count >= MAX_JOURNAL) return ST_BAD_ARG;
    entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    entry->existed = existed;
    entry->prior_revision = revision;
    if (prior != NULL) {
        entry->prior = *prior;
        snprintf(entry->id, sizeof(entry->id), "%s", prior->id);
    } else if (id != NULL) {
        snprintf(entry->id, sizeof(entry->id), "%s", id);
    }
    ++journal->count;
    return ST_OK;
}

int jrn_depth(const Journal *journal)
{
    return journal->count;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int steps, int64_t *revision)
{
    int index;
    int64_t restored = reg->revision;
    if (steps < 1 || steps > journal->count) return ST_RANGE;
    for (index = 0; index < steps; ++index) {
        JournalEntry *entry = &journal->entries[journal->count - 1];
        restored = entry->prior_revision;
        if (entry->existed) reg_replace(reg, &entry->prior);
        else reg_drop(reg, entry->id);
        --journal->count;
    }
    reg_set_revision(reg, restored);
    *revision = restored;
    return ST_OK;
}
