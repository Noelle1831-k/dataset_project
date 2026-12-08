#include "common.h"

void jrn_init(JournalLog *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_clear(JournalLog *journal) {
    size_t idx;
    for (idx = 0; idx < journal->len; idx++) squad_list_free(&journal->entries[idx].squads);
    journal->len = 0;
}

void jrn_free(JournalLog *journal) {
    jrn_clear(journal);
    free(journal->entries);
    memset(journal, 0, sizeof(*journal));
}

bool jrn_record(JournalLog *journal, const char *kind, const GameState *state,
                const Registry *registry) {
    JournalEntry *entry;
    if (journal->len == journal->cap) {
        size_t next = journal->cap == 0 ? 8 : journal->cap * 2;
        JournalEntry *grown = (JournalEntry *)realloc(journal->entries, next * sizeof(JournalEntry));
        if (grown == NULL) return false;
        journal->entries = grown;
        journal->cap = next;
    }
    entry = &journal->entries[journal->len];
    memset(entry, 0, sizeof(*entry));
    strncpy(entry->kind, kind, BF_NAME_MAX - 1);
    entry->state = *state;
    entry->squads = reg_clone(registry);
    journal->len++;
    return true;
}

size_t jrn_depth(const JournalLog *journal) {
    return journal->len;
}

bool jrn_replay(JournalLog *journal, int steps, JournalEntry *out) {
    size_t idx;
    size_t index;
    if (steps < 1 || (size_t)steps > journal->len) return false;
    index = journal->len - (size_t)steps;
    memset(out, 0, sizeof(*out));
    out->state = journal->entries[index].state;
    out->squads = journal->entries[index].squads;
    for (idx = index + 1; idx < journal->len; idx++) {
        squad_list_free(&journal->entries[idx].squads);
    }
    journal->entries[index].squads.items = NULL;
    journal->entries[index].squads.len = 0;
    journal->len = index;
    return true;
}
