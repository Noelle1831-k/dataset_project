#include "common.h"

void jrn_clear(Journal *journal) {
    journal->depth = 0;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

bool jrn_has_history(const Journal *journal) {
    return journal->depth > 0;
}

void jrn_record(Journal *journal, const Board *board, const char *chain_id) {
    if (journal->depth >= MAX_JOURNAL) return;
    JournalEntry *entry = &journal->entries[journal->depth];
    entry->board = *board;
    snprintf(entry->chain_id, sizeof(entry->chain_id), "%s", chain_id);
    journal->depth += 1;
}

StatusCode jrn_replay(Journal *journal, Registry *registry, Board *out) {
    if (journal->depth <= 0) return ST_EMPTY;
    journal->depth -= 1;
    JournalEntry *entry = &journal->entries[journal->depth];
    *out = entry->board;
    reg_remove_last(registry, entry->chain_id);
    return ST_OK;
}
