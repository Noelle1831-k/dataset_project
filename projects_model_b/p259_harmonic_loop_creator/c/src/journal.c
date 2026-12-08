#include "common.h"

static JournalEntry *find_entry(Journal *journal, const char *loop_id, bool create) {
    for (int index = 0; index < journal->count; ++index) {
        if (strcmp(journal->entries[index].loop_id, loop_id) == 0) {
            return &journal->entries[index];
        }
    }
    if (!create || journal->count >= MAX_LOOPS) {
        return NULL;
    }
    JournalEntry *entry = &journal->entries[journal->count++];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->loop_id, sizeof(entry->loop_id), "%s", loop_id);
    return entry;
}

StatusCode jrn_record(Journal *journal, const Loop *loop) {
    JournalEntry *entry = find_entry(journal, loop->id, true);
    if (entry == NULL || entry->history.count >= MAX_HISTORY) {
        return ST_RANGE;
    }
    entry->history.snapshots[entry->history.count++] = *loop;
    return ST_OK;
}

int jrn_depth(const Journal *journal, const char *loop_id) {
    for (int index = 0; index < journal->count; ++index) {
        if (strcmp(journal->entries[index].loop_id, loop_id) == 0) {
            return journal->entries[index].history.count;
        }
    }
    return 0;
}

StatusCode jrn_rollback(Journal *journal, const char *loop_id, int steps,
                        Loop *snapshot) {
    JournalEntry *entry = find_entry(journal, loop_id, false);
    if (entry == NULL || entry->history.count == 0) {
        return ST_EMPTY;
    }
    if (steps > entry->history.count) {
        return ST_RANGE;
    }
    int index = entry->history.count - steps;
    *snapshot = entry->history.snapshots[index];
    entry->history.count = index;
    return ST_OK;
}
