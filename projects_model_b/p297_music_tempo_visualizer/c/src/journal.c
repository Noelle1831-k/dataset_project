#include "common.h"

void jrn_init(Journal *jrn) {
    memset(jrn, 0, sizeof(*jrn));
}

JournalEntry *jrn_find(Journal *jrn, const char *id, bool create) {
    int index = 0;
    JournalEntry *entry = NULL;
    for (index = 0; index < jrn->len; ++index) {
        if (strcmp(jrn->entries[index].id, id) == 0) {
            return &jrn->entries[index];
        }
    }
    if (!create || jrn->len >= MAX_TRACKS) {
        return NULL;
    }
    entry = &jrn->entries[jrn->len];
    memset(entry, 0, sizeof(*entry));
    strncpy(entry->id, id, MAX_ID - 1);
    entry->id[MAX_ID - 1] = '\0';
    jrn->len += 1;
    return entry;
}

void jrn_record(Journal *jrn, const char *id, int bar, int64_t old_value) {
    JournalEntry *entry = jrn_find(jrn, id, true);
    Undo *grown = NULL;
    if (entry == NULL) {
        return;
    }
    if (entry->len >= entry->cap) {
        int next = entry->cap == 0 ? 4 : entry->cap * 2;
        grown = (Undo *)realloc(entry->items, sizeof(Undo) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        entry->items = grown;
        entry->cap = next;
    }
    entry->items[entry->len].bar = bar;
    entry->items[entry->len].old_value = old_value;
    entry->len += 1;
}

bool jrn_has_undo(Journal *jrn, const char *id) {
    JournalEntry *entry = jrn_find(jrn, id, false);
    return entry != NULL && entry->len > 0;
}

bool jrn_pop(Journal *jrn, const char *id, int *bar, int64_t *old_value) {
    JournalEntry *entry = jrn_find(jrn, id, false);
    if (entry == NULL || entry->len == 0) {
        return false;
    }
    entry->len -= 1;
    *bar = entry->items[entry->len].bar;
    *old_value = entry->items[entry->len].old_value;
    return true;
}

void jrn_clear(Journal *jrn, const char *id) {
    JournalEntry *entry = jrn_find(jrn, id, false);
    if (entry != NULL) {
        entry->len = 0;
    }
}

void jrn_free(Journal *jrn) {
    int index = 0;
    for (index = 0; index < jrn->len; ++index) {
        free(jrn->entries[index].items);
        jrn->entries[index].items = NULL;
        jrn->entries[index].len = 0;
        jrn->entries[index].cap = 0;
    }
    jrn->len = 0;
}
