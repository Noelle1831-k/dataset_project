#include "common.h"

static bool jrn_reserve(Journal *journal, int wanted) {
    if (wanted <= journal->capacity) {
        return true;
    }
    int capacity = journal->capacity == 0 ? 8 : journal->capacity;
    while (capacity < wanted) {
        capacity *= 2;
    }
    JournalEntry *items = realloc(journal->items,
                                  (size_t)capacity * sizeof(JournalEntry));
    if (items == NULL) {
        return false;
    }
    journal->items = items;
    journal->capacity = capacity;
    return true;
}

bool jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
    return true;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

int jrn_size(const Journal *journal) { return journal->count; }

bool jrn_record(Journal *journal, const char *op, const char *id,
                const Device *previous) {
    if (!jrn_reserve(journal, journal->count + 1)) {
        return false;
    }
    JournalEntry *entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->op, sizeof(entry->op), "%s", op);
    snprintf(entry->id, sizeof(entry->id), "%s", id);
    entry->has_previous = previous != NULL;
    if (previous != NULL) {
        entry->previous = *previous;
    }
    journal->count++;
    return true;
}

bool jrn_pop(Journal *journal, JournalEntry *out) {
    if (journal->count == 0) {
        return false;
    }
    journal->count--;
    *out = journal->items[journal->count];
    return true;
}
