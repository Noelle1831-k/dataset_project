#include "app.h"

void history_init(History *history) {
    history->entries = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_free(History *history) {
    int index;
    for (index = 0; index < history->count; index += 1) {
        free(history->entries[index].notes);
    }
    free(history->entries);
    history_init(history);
}

static int history_reserve(History *history, int needed) {
    int capacity;
    JournalEntry *grown;
    if (needed <= history->capacity) {
        return 1;
    }
    capacity = history->capacity == 0 ? 4 : history->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (JournalEntry *)realloc(history->entries,
                                    (size_t)capacity * sizeof(JournalEntry));
    if (grown == NULL) {
        return 0;
    }
    history->entries = grown;
    history->capacity = capacity;
    return 1;
}

int history_push(History *history, const char *action, int ident,
                 const int *notes, int length, int has_notes) {
    JournalEntry *entry;
    if (!history_reserve(history, history->count + 1)) {
        return 0;
    }
    entry = &history->entries[history->count];
    snprintf(entry->action, sizeof(entry->action), "%s", action);
    entry->ident = ident;
    entry->notes = NULL;
    entry->length = has_notes ? length : 0;
    entry->has_notes = has_notes;
    if (has_notes && length > 0) {
        entry->notes = (int *)malloc((size_t)length * sizeof(int));
        if (entry->notes == NULL) {
            return 0;
        }
        memcpy(entry->notes, notes, (size_t)length * sizeof(int));
    }
    history->count += 1;
    return 1;
}

int history_undo(History *history, Store *store, char *action, int *ident) {
    JournalEntry entry;
    int scratch[NOTE_LIMIT];
    int scratch_length = 0;
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    entry = history->entries[history->count];
    snprintf(action, 8, "%s", entry.action);
    *ident = entry.ident;
    if (strcmp(entry.action, "ADD") == 0) {
        store_remove(store, entry.ident, scratch, &scratch_length);
    } else if (strcmp(entry.action, "UPDATE") == 0) {
        store_update(store, entry.ident, entry.notes, entry.length);
    } else if (strcmp(entry.action, "DELETE") == 0) {
        store_insert(store, entry.ident, entry.notes, entry.length);
    } else {
        free(entry.notes);
        return 0;
    }
    free(entry.notes);
    return 1;
}

int history_depth(const History *history) {
    return history->count;
}
