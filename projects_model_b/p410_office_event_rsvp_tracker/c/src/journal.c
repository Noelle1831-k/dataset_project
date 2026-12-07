#include "common.h"

bool jrn_init(Journal *journal) {
    journal->cap = 64;
    journal->n = 0;
    journal->items = malloc(sizeof(JournalEntry) * (size_t)journal->cap);
    return journal->items != NULL;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->n = 0;
    journal->cap = 0;
}

bool jrn_record(Journal *journal, const char *id, const Event *snapshot, bool had_event) {
    if (journal->n == journal->cap) {
        if (journal->cap >= MAX_JOURNAL) {
            return false;
        }
        int next = journal->cap * 2;
        JournalEntry *grown = realloc(journal->items,
                                      sizeof(JournalEntry) * (size_t)next);
        if (grown == NULL) {
            return false;
        }
        journal->items = grown;
        journal->cap = next;
    }
    JournalEntry *entry = &journal->items[journal->n++];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->event_id, ID_SIZE, "%s", id);
    entry->had_event = had_event;
    if (had_event && snapshot != NULL) {
        entry->snapshot = *snapshot;
    }
    return true;
}

void jrn_discard(Journal *journal, const char *id) {
    int keep = 0;
    for (int index = 0; index < journal->n; index++) {
        if (strcmp(journal->items[index].event_id, id) != 0) {
            if (keep != index) {
                journal->items[keep] = journal->items[index];
            }
            keep++;
        }
    }
    journal->n = keep;
}

StatusCode jrn_rollback(Registry *registry, Journal *journal, const char *id,
                        int steps, int *restored) {
    int selected[MAX_JOURNAL];
    int count = 0;
    for (int index = journal->n - 1; index >= 0 && count < steps; index--) {
        if (strcmp(journal->items[index].event_id, id) == 0) {
            selected[count++] = index;
        }
    }
    if (count == 0) {
        *restored = 0;
        return ST_EMPTY;
    }
    JournalEntry *oldest = &journal->items[selected[count - 1]];
    if (oldest->had_event) {
        reg_put(registry, &oldest->snapshot);
    } else {
        reg_remove(registry, id);
    }
    int keep = 0;
    int cursor = count - 1;
    for (int index = 0; index < journal->n; index++) {
        if (cursor >= 0 && selected[cursor] == index) {
            cursor--;
            continue;
        }
        if (keep != index) {
            journal->items[keep] = journal->items[index];
        }
        keep++;
    }
    journal->n = keep;
    *restored = count;
    return ST_OK;
}
