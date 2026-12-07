#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_free(Journal *journal) {
    free(journal->items);
    jrn_init(journal);
}

int jrn_record(Journal *journal, int action, const Route *before,
               const char *rid) {
    if (journal->count == journal->capacity) {
        size_t next = journal->capacity == 0 ? 32 : journal->capacity * 2;
        JournalEntry *grown = (JournalEntry *)realloc(
            journal->items, next * sizeof(JournalEntry));
        if (grown == NULL) {
            return cli_fail("INTERNAL");
        }
        journal->items = grown;
        journal->capacity = next;
    }
    JournalEntry *entry = &journal->items[journal->count++];
    entry->action = action;
    strncpy(entry->rid, rid, ROUTE_ID_MAX);
    entry->rid[ROUTE_ID_MAX] = '\0';
    entry->has_before = before != NULL;
    if (before != NULL) {
        entry->before = *before;
    }
    return 0;
}

int64_t jrn_rollback(Journal *journal, int64_t steps, Registry *registry) {
    if (steps < 0 || (size_t)steps > journal->count) {
        cli_fail("RANGE");
        return -1;
    }
    for (int64_t index = 0; index < steps; ++index) {
        JournalEntry entry = journal->items[--journal->count];
        if (entry.has_before) {
            if (reg_put(registry, &entry.before) != 0) {
                return -1;
            }
        } else {
            reg_remove(registry, entry.rid);
        }
    }
    return steps;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}
