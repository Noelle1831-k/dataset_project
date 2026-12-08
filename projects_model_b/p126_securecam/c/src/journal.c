#include "common.h"

static bool jrn_reserve(Journal *journal, size_t needed) {
    JournalEntry *grown = NULL;
    size_t capacity = 0;
    if (needed <= journal->capacity) {
        return true;
    }
    capacity = journal->capacity == 0 ? 8 : journal->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (JournalEntry *)realloc(
        journal->entries, capacity * sizeof(JournalEntry));
    if (grown == NULL) {
        return false;
    }
    journal->entries = grown;
    journal->capacity = capacity;
    return true;
}

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_free(Journal *journal) {
    size_t index = 0;
    for (; index < journal->count; index += 1) {
        free(journal->entries[index].state.items);
    }
    free(journal->entries);
    memset(journal, 0, sizeof(*journal));
}

bool jrn_record(Journal *journal, Snapshot *snapshot, const char *action) {
    if (journal->count == SC_HISTORY_LIMIT) {
        free(journal->entries[0].state.items);
        memmove(journal->entries, journal->entries + 1,
                (journal->count - 1) * sizeof(JournalEntry));
        journal->count -= 1;
    }
    if (!jrn_reserve(journal, journal->count + 1)) {
        return false;
    }
    snprintf(journal->entries[journal->count].action,
             sizeof(journal->entries[journal->count].action),
             "%s", action);
    journal->entries[journal->count].state = *snapshot;
    snapshot->items = NULL;
    snapshot->count = 0;
    journal->count += 1;
    return true;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

bool jrn_can_rollback(const Journal *journal, int steps) {
    return steps >= 1 && (size_t)steps <= journal->count;
}

int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    int applied = 0;
    while (applied < steps && journal->count > 0) {
        JournalEntry *entry = &journal->entries[journal->count - 1];
        reg_restore(registry, &entry->state);
        free(entry->state.items);
        entry->state.items = NULL;
        journal->count -= 1;
        applied += 1;
    }
    return applied;
}
