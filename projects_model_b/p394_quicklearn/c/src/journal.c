#include "common.h"

bool jrn_init(Journal *journal) {
    journal->cap = 8;
    journal->len = 0;
    journal->records = (JournalRecord *)malloc(journal->cap * sizeof(JournalRecord));
    return journal->records != NULL;
}

void jrn_free(Journal *journal) {
    free(journal->records);
    journal->records = NULL;
    journal->len = 0;
    journal->cap = 0;
}

bool jrn_record(Journal *journal, const Entity *before, const Entity *after) {
    JournalRecord *grown = NULL;
    JournalRecord *slot = NULL;
    if (journal->len == journal->cap) {
        size_t next_cap = journal->cap * 2;
        grown = (JournalRecord *)realloc(journal->records,
                                         next_cap * sizeof(JournalRecord));
        if (grown == NULL) return false;
        journal->records = grown;
        journal->cap = next_cap;
    }
    slot = &journal->records[journal->len];
    memset(slot, 0, sizeof(*slot));
    if (before != NULL) {
        slot->before = *before;
        slot->has_before = true;
    }
    if (after != NULL) {
        slot->after = *after;
        slot->has_after = true;
    }
    journal->len += 1;
    return true;
}

bool jrn_empty(const Journal *journal) {
    return journal->len == 0;
}

size_t jrn_depth(const Journal *journal) {
    return journal->len;
}

int jrn_undo(Journal *journal, Registry *registry, int steps,
             char *ids_text, size_t text_size) {
    int reverted = 0;
    size_t offset = 0;
    ids_text[0] = '\0';
    while (steps > 0 && journal->len > 0) {
        JournalRecord *record = &journal->records[journal->len - 1];
        const char *identifier = NULL;
        Entity removed;
        if (record->has_before) {
            if (reg_find(registry, record->before.id) == NULL) {
                (void)reg_add(registry, &record->before);
            } else {
                (void)reg_replace(registry, &record->before);
            }
            identifier = record->before.id;
        } else if (record->has_after) {
            reg_remove(registry, record->after.id, &removed);
            identifier = record->after.id;
        }
        if (identifier != NULL && offset < text_size) {
            int written = snprintf(ids_text + offset, text_size - offset,
                                   "%s%s", reverted > 0 ? "," : "", identifier);
            if (written > 0) offset += (size_t)written;
        }
        journal->len -= 1;
        reverted += 1;
        steps -= 1;
    }
    return reverted;
}
