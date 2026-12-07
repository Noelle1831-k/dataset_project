#include "common.h"

void jrn_push(Journal *jrn, const Snapshot *snapshot) {
    if (jrn->size >= JOURNAL_CAPACITY) {
        for (size_t i = 1; i < jrn->size; i++) {
            jrn->entries[i - 1] = jrn->entries[i];
        }
        jrn->size--;
    }
    jrn->entries[jrn->size] = *snapshot;
    jrn->size++;
}

int jrn_size(const Journal *jrn) {
    return (int)jrn->size;
}

void jrn_clear(Journal *jrn) {
    jrn->size = 0;
}

bool jrn_rollback(Journal *jrn, Registry *reg, int64_t n, const char **error) {
    if (jrn->size == 0) {
        *error = "EMPTY_JOURNAL";
        return false;
    }
    if (n < 1 || n > (int64_t)jrn->size) {
        *error = "RANGE";
        return false;
    }
    for (int64_t step = 0; step < n; step++) {
        Snapshot snapshot = jrn->entries[jrn->size - 1];
        jrn->size--;
        reg_restore(reg, &snapshot);
    }
    jrn->rollback_ops += n;
    *error = NULL;
    return true;
}
