#include "common.h"

void jrn_record(Journal *jrn, int kind, const char *id) {
    if (jrn->count >= MAX_JOURNAL) return;
    jrn->entries[jrn->count].kind = kind;
    strcpy(jrn->entries[jrn->count].id, id);
    ++jrn->count;
}

bool jrn_empty(const Journal *jrn) {
    return jrn->count == 0;
}

int jrn_rollback(Journal *jrn, Registry *reg, int steps) {
    int restored = 0;
    while (restored < steps && jrn->count > 0) {
        const JournalEntry entry = jrn->entries[--jrn->count];
        if (entry.kind == 1) {
            Dataset *dataset = reg_find(reg, entry.id);
            if (dataset != NULL && dataset->nrows > 0) --dataset->nrows;
        } else {
            reg_remove(reg, entry.id);
        }
        ++restored;
    }
    return restored;
}
