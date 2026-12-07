#include "common.h"

void jrn_clear(Journal *journal) {
    journal->count = 0;
}

void jrn_record(Journal *journal, const char *action, const Registry *reg) {
    if (journal->count >= MAX_HISTORY) {
        memmove(&journal->snaps[0], &journal->snaps[1],
                sizeof(Registry) * (MAX_HISTORY - 1));
        memmove(&journal->actions[0], &journal->actions[1],
                sizeof(journal->actions[0]) * (MAX_HISTORY - 1));
        journal->count = MAX_HISTORY - 1;
    }
    journal->snaps[journal->count] = *reg;
    snprintf(journal->actions[journal->count], sizeof(journal->actions[0]),
             "%s", action);
    journal->count++;
}

int jrn_undo(Journal *journal, Registry *reg, char *action, size_t cap) {
    if (journal->count <= 0) return 0;
    journal->count--;
    *reg = journal->snaps[journal->count];
    snprintf(action, cap, "%s", journal->actions[journal->count]);
    return 1;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}
