#include "common.h"

bool jrn_record(Journal *journal, const Registry *reg) {
    if (journal->len == journal->cap) {
        size_t next = journal->cap ? journal->cap * 2 : 16;
        Registry *fresh = realloc(journal->frames, next * sizeof(Registry));
        if (fresh == NULL) return false;
        journal->frames = fresh;
        journal->cap = next;
    }
    if (!reg_clone(reg, &journal->frames[journal->len])) return false;
    journal->len += 1;
    journal->transactions += 1;
    return true;
}

const char *jrn_rollback(Journal *journal, Registry *reg, int64_t steps,
        char *out, size_t cap) {
    if (steps < 1 || steps > 50) return "ERR RANGE";
    if (journal->len == 0 || (size_t)steps > journal->len) return "ERR EMPTY";
    for (int64_t index = 0; index < steps; ++index) {
        journal->len -= 1;
        reg_restore(reg, &journal->frames[journal->len]);
    }
    snprintf(out, cap, "OK ROLLBACK steps=%" PRId64, steps);
    return NULL;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->len; ++index) {
        reg_free(&journal->frames[index]);
    }
    free(journal->frames);
    journal->frames = NULL;
    journal->len = 0;
    journal->cap = 0;
}
