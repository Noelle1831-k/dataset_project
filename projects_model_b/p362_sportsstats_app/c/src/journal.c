#include "common.h"

void jrn_init(Journal *journal) {
    journal->snapshots = NULL;
    journal->length = 0;
    journal->capacity = 0;
}

int jrn_history(const Journal *journal) {
    return journal->length;
}

bool jrn_capture(Journal *journal, const Registry *registry) {
    if (journal->length >= journal->capacity) {
        int capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Registry *grown = (Registry *)realloc(journal->snapshots,
                                              (size_t)capacity * sizeof(Registry));
        if (grown == NULL) {
            return false;
        }
        journal->snapshots = grown;
        journal->capacity = capacity;
    }
    journal->snapshots[journal->length] = *registry;
    journal->length++;
    return true;
}

StatusCode jrn_rewind(Journal *journal, Registry *registry, int64_t steps,
                      int *remaining) {
    if (steps < 0 || steps > journal->length) {
        return err_status(ST_ROLLBACK, "steps=%" PRId64, steps);
    }
    int target = journal->length - (int)steps;
    if (steps > 0) {
        *registry = journal->snapshots[target];
    }
    journal->length = target;
    *remaining = target;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->snapshots);
    journal->snapshots = NULL;
    journal->length = 0;
    journal->capacity = 0;
}
