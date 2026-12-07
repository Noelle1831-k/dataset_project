#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->size = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->size = 0;
    journal->capacity = 0;
}

static bool jrn_grow(Journal *journal) {
    if (journal->size < journal->capacity) {
        return true;
    }
    size_t next = journal->capacity == 0 ? 8 : journal->capacity * 2;
    JournalEntry *items = realloc(journal->items, next * sizeof(JournalEntry));
    if (items == NULL) {
        return false;
    }
    journal->items = items;
    journal->capacity = next;
    return true;
}

void jrn_record(Journal *journal, const char *action, const char *learner_id,
                const Learner *before) {
    if (!jrn_grow(journal)) {
        return;
    }
    JournalEntry *entry = &journal->items[journal->size];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->action, sizeof(entry->action), "%s", action);
    snprintf(entry->learner_id, sizeof(entry->learner_id), "%s", learner_id);
    entry->present = before != NULL;
    if (before != NULL) {
        entry->before = *before;
    }
    journal->size += 1;
}

int64_t jrn_replay(Journal *journal, Registry *registry, int64_t steps) {
    int64_t restored = 0;
    while (restored < steps && journal->size > 0) {
        JournalEntry *entry = &journal->items[journal->size - 1];
        if (!entry->present) {
            reg_remove(registry, entry->learner_id);
        } else {
            reg_replace(registry, &entry->before);
        }
        journal->size -= 1;
        restored += 1;
    }
    return restored;
}
