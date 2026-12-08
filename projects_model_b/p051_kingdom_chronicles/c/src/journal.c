#include "common.h"

StatusCode jrn_init(Journal *journal) {
    journal->head = 0;
    journal->count = 0;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    journal->head = 0;
    journal->count = 0;
}

void jrn_capture(Journal *journal, const char *kid, const Kingdom *before, JournalKind kind,
                 int64_t turn) {
    if (journal->count == MAX_JOURNAL) {
        journal->head = (journal->head + 1) % MAX_JOURNAL;
        journal->count -= 1;
    }
    size_t slot = (journal->head + journal->count) % MAX_JOURNAL;
    JournalEntry *entry = &journal->entries[slot];
    memset(entry, 0, sizeof(JournalEntry));
    snprintf(entry->kid, sizeof(entry->kid), "%s", kid);
    entry->has_before = before != NULL;
    if (before != NULL) {
        entry->before = *before;
    }
    entry->kind = kind;
    entry->turn = turn;
    journal->count += 1;
}

size_t jrn_size(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps, int64_t *restored,
                        int64_t *turn) {
    if (steps <= 0) {
        return ST_RANGE;
    }
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    size_t take = (size_t)steps;
    if (take > journal->count) {
        take = journal->count;
    }
    int64_t count = 0;
    int64_t clock = registry->turn;
    for (size_t index = 0; index < take; index += 1) {
        size_t slot = (journal->head + journal->count - 1) % MAX_JOURNAL;
        JournalEntry *entry = &journal->entries[slot];
        if (entry->kind == JRN_FOUND) {
            reg_remove(registry, entry->kid);
        } else {
            reg_restore(registry, entry->kid, &entry->before);
        }
        clock = entry->turn;
        journal->count -= 1;
        count += 1;
    }
    registry->turn = clock;
    *restored = count;
    *turn = clock;
    return ST_OK;
}
