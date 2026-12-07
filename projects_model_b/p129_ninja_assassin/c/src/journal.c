#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

void jrn_record(Journal *journal, const char *ident, const char *op,
                const Target *before, const Target *after) {
    JournalEntry *entry;
    if (journal->count == MAX_TARGETS) {
        memmove(&journal->items[0], &journal->items[1],
                (size_t)(MAX_TARGETS - 1) * sizeof(JournalEntry));
        journal->count -= 1;
    }
    entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->ident, sizeof(entry->ident), "%s", ident);
    snprintf(entry->op, sizeof(entry->op), "%s", op);
    if (before != NULL) { entry->has_before = 1; entry->before = *before; }
    if (after != NULL) { entry->has_after = 1; entry->after = *after; }
    journal->count += 1;
}

int jrn_take(Journal *journal, int steps, JournalEntry batch[]) {
    int i, start;
    if (steps <= 0 || steps > journal->count) return 0;
    start = journal->count - steps;
    for (i = 0; i < steps; ++i) batch[i] = journal->items[start + i];
    journal->count = start;
    return steps;
}
