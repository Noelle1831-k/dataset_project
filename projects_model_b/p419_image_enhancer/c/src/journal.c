#include "common.h"

static JournalEntry *jrn_entry(Journal *journal, const char *id, bool create) {
    for (size_t index = 0; index < journal->count; index++) {
        if (strcmp(journal->entries[index].id, id) == 0) {
            return &journal->entries[index];
        }
    }
    if (!create) {
        return NULL;
    }
    if (journal->count == journal->cap) {
        size_t next = journal->cap == 0 ? 8 : journal->cap * 2;
        JournalEntry *entries = (JournalEntry *)realloc(journal->entries, next * sizeof(JournalEntry));
        if (entries == NULL) {
            return NULL;
        }
        journal->entries = entries;
        journal->cap = next;
    }
    JournalEntry *entry = &journal->entries[journal->count++];
    memset(entry, 0, sizeof(JournalEntry));
    strncpy(entry->id, id, MAX_ID);
    return entry;
}

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    for (size_t entry = 0; entry < journal->count; entry++) {
        for (size_t index = 0; index < journal->entries[entry].count; index++) {
            dom_free(&journal->entries[entry].stack[index]);
        }
        free(journal->entries[entry].stack);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->cap = 0;
}

void jrn_record(Journal *journal, const Image *image) {
    JournalEntry *entry = jrn_entry(journal, image->id, true);
    if (entry == NULL) {
        return;
    }
    if (entry->count == entry->cap) {
        size_t next = entry->cap == 0 ? 8 : entry->cap * 2;
        Image *stack = (Image *)realloc(entry->stack, next * sizeof(Image));
        if (stack == NULL) {
            return;
        }
        entry->stack = stack;
        entry->cap = next;
    }
    if (entry->count == MAX_DEPTH) {
        dom_free(&entry->stack[0]);
        memmove(entry->stack, entry->stack + 1, (entry->count - 1) * sizeof(Image));
        entry->count--;
    }
    entry->stack[entry->count++] = dom_clone(image);
}

size_t jrn_depth(Journal *journal, const char *id) {
    JournalEntry *entry = jrn_entry(journal, id, false);
    return entry == NULL ? 0 : entry->count;
}

bool jrn_take(Journal *journal, const char *id, int steps, Image *snapshot) {
    JournalEntry *entry = jrn_entry(journal, id, false);
    if (entry == NULL || steps < 1 || (size_t)steps > entry->count) {
        return false;
    }
    const size_t index = entry->count - (size_t)steps;
    *snapshot = dom_clone(&entry->stack[index]);
    if (snapshot->px == NULL) {
        return false;
    }
    for (size_t cursor = index; cursor < entry->count; cursor++) {
        dom_free(&entry->stack[cursor]);
    }
    entry->count = index;
    return true;
}
