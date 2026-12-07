#include "common.h"

JrnContext *jrn_create(void) {
    return (JrnContext *)lex_calloc(1, sizeof(JrnContext));
}

void jrn_destroy(JrnContext *journal) {
    if (journal == NULL) {
        return;
    }
    for (size_t index = 0; index < journal->count; ++index) {
        free(journal->entries[index].action);
        dom_state_destroy(journal->entries[index].state);
    }
    free(journal->entries);
    free(journal);
}

bool jrn_record(JrnContext *journal, const char *action, RegContext *reg) {
    if (journal->count == journal->capacity) {
        const size_t next = journal->capacity == 0 ? 4 : journal->capacity * 2;
        JrnEntry *entries =
            (JrnEntry *)lex_realloc(journal->entries, next * sizeof(JrnEntry));
        if (entries == NULL) {
            return false;
        }
        journal->entries = entries;
        journal->capacity = next;
    }
    JrnEntry *entry = &journal->entries[journal->count];
    entry->action = lex_strdup(action);
    entry->state = reg_snapshot(reg);
    if (entry->action == NULL || entry->state == NULL) {
        free(entry->action);
        dom_state_destroy(entry->state);
        return false;
    }
    journal->count += 1;
    return true;
}

size_t jrn_count(const JrnContext *journal) {
    return journal->count;
}

DomState *jrn_undo(JrnContext *journal, int64_t steps) {
    if (steps <= 0 || (size_t)steps > journal->count) {
        return NULL;
    }
    const size_t mark = journal->count - (size_t)steps;
    DomState *state = journal->entries[mark].state;
    journal->entries[mark].state = NULL;
    for (size_t index = mark; index < journal->count; ++index) {
        free(journal->entries[index].action);
        journal->entries[index].action = NULL;
        if (index > mark) {
            dom_state_destroy(journal->entries[index].state);
            journal->entries[index].state = NULL;
        }
    }
    journal->count = mark;
    return state;
}
