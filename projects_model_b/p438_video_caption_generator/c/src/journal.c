#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_free(Journal *journal) {
    free(journal->items);
    memset(journal, 0, sizeof(*journal));
}

const char *jrn_record(Journal *journal, const JournalEntry *entry) {
    if (journal->count == journal->cap) {
        int next_cap = journal->cap == 0 ? 16 : journal->cap * 2;
        JournalEntry *grown = (JournalEntry *)realloc(
            journal->items, sizeof(JournalEntry) * (size_t)next_cap);
        if (grown == NULL) return "STATE";
        journal->items = grown;
        journal->cap = next_cap;
    }
    journal->items[journal->count] = *entry;
    journal->count++;
    return NULL;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

const JournalEntry *jrn_peek(const Journal *journal) {
    if (journal->count == 0) return NULL;
    return &journal->items[journal->count - 1];
}

int jrn_rollback(Journal *journal, int64_t steps, InverseFn inverse, void *ctx,
                 int64_t *applied, char *error) {
    if (steps < 0 || steps > (int64_t)journal->count) {
        strcpy(error, "RANGE");
        return 0;
    }
    *applied = 0;
    while (*applied < steps) {
        const JournalEntry entry = journal->items[journal->count - 1];
        journal->count--;
        const char *problem = inverse(ctx, &entry);
        if (problem != NULL) {
            strcpy(error, problem);
            return 0;
        }
        (*applied)++;
    }
    return 1;
}
