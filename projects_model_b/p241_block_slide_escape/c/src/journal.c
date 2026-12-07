#include "common.h"

void jrn_reset(Journal *journal) {
    journal->count = 0;
}

void jrn_record(Journal *journal, const char *kind, int score, const Board *board,
                const Registry *reg) {
    if (journal->count >= JRN_MAX) {
        return;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    strncpy(entry->kind, kind, sizeof(entry->kind) - 1);
    entry->kind[sizeof(entry->kind) - 1] = '\0';
    entry->score = score;
    dom_clone(board, &entry->board);
    reg_snapshot(reg, &entry->reg);
    journal->count += 1;
}

int jrn_total(const Journal *journal) {
    int total = 0;
    for (int i = 0; i < journal->count; ++i) {
        total += journal->entries[i].score;
    }
    return total;
}

int jrn_values(const Journal *journal, int *out, int cap) {
    int count = journal->count;
    if (count > cap) {
        count = cap;
    }
    for (int i = 0; i < count; ++i) {
        out[i] = journal->entries[i].score;
    }
    return count;
}

int jrn_rewind(Journal *journal, int count, JournalEntry *out) {
    if (journal->count == 0) {
        return 0;
    }
    int actual = count;
    if (actual > journal->count) {
        actual = journal->count;
    }
    *out = journal->entries[journal->count - actual];
    journal->count -= actual;
    return actual;
}
