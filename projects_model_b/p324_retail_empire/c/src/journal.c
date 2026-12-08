#include "common.h"

void jrn_append(Journal *journal, const Parsed *parsed) {
    if (journal->count >= MAX_JOURNAL) return;
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->cmd, sizeof(entry->cmd), "%s", parsed->cmd);
    entry->argc = parsed->argc;
    for (int i = 0; i < parsed->argc; ++i) {
        snprintf(entry->args[i], sizeof(entry->args[i]), "%s", parsed->args[i]);
    }
    journal->count += 1;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rollback(Journal *journal, int count) {
    if (count < 1 || count > journal->count) return ST_RANGE;
    journal->count -= count;
    return ST_OK;
}

void jrn_clear(Journal *journal) {
    journal->count = 0;
}
