#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->cap = 0;
}

static bool jrn_reserve(Journal *journal, int need) {
    if (need <= journal->cap) {
        return true;
    }
    int next = journal->cap == 0 ? 16 : journal->cap * 2;
    while (next < need) {
        next = next * 2;
    }
    Entry *grown = (Entry *)realloc(journal->items, (size_t)next * sizeof(Entry));
    if (grown == NULL) {
        return false;
    }
    journal->items = grown;
    journal->cap = next;
    return true;
}

void jrn_record(Journal *journal, int action, const char *body_id,
                const Body *before, const Body *after) {
    if (!jrn_reserve(journal, journal->count + 1)) {
        return;
    }
    Entry *entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(Entry));
    entry->action = action;
    memcpy(entry->id, body_id, strlen(body_id) + 1);
    if (before != NULL) {
        entry->has_before = true;
        entry->before = *before;
    }
    if (after != NULL) {
        entry->has_after = true;
        entry->after = *after;
    }
    journal->count += 1;
}

int jrn_revisions(const Journal *journal) {
    return journal->count;
}

int jrn_revisions_for(const Journal *journal, const char *body_id) {
    int total = 0;
    for (int i = 0; i < journal->count; ++i) {
        if (strcmp(journal->items[i].id, body_id) == 0) {
            total += 1;
        }
    }
    return total;
}

bool jrn_rollback(Journal *journal, Registry *reg, int64_t steps, int64_t *remaining) {
    int64_t undone = 0;
    Body discarded;
    if (journal->count == 0) {
        return false;
    }
    while (undone < steps && journal->count > 0) {
        Entry *entry = &journal->items[journal->count - 1];
        if (!entry->has_before) {
            reg_remove(reg, entry->id, &discarded);
        } else {
            reg_replace(reg, &entry->before);
        }
        journal->count -= 1;
        undone += 1;
    }
    *remaining = (int64_t)journal->count;
    return true;
}
