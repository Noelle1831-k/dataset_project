#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

bool jrn_empty(const Journal *journal) {
    return journal->top == 0;
}

int jrn_size(const Journal *journal) {
    return journal->top;
}

void jrn_push(Journal *journal, JKind kind, const FileRecord *prior) {
    if (journal->top >= MAX_HISTORY) return;
    journal->entries[journal->top].kind = kind;
    journal->entries[journal->top].prior = *prior;
    ++journal->top;
}

int jrn_rollback(Journal *journal, Registry *reg, int steps) {
    int applied = 0;
    while (applied < steps && journal->top > 0) {
        JournalEntry entry = journal->entries[--journal->top];
        if (entry.kind == J_INDEX) reg_remove(reg, entry.prior.id);
        else reg_put(reg, &entry.prior);
        ++applied;
    }
    return applied;
}
