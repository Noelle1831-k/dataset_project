#include "common.h"

int jrn_depth(const Journal *journal) {
    return journal->count;
}

void jrn_record(Journal *journal, const Registry *registry) {
    if (jrn_depth(journal) >= MAX_JOURNAL) {
        for (int index = 0; index < journal->count - 1; ++index) {
            journal->items[index] = journal->items[index + 1];
        }
        journal->count -= 1;
    }
    reg_snapshot(registry, &journal->items[journal->count]);
    journal->count += 1;
}

bool jrn_rollback(Journal *journal, Registry *registry, int64_t *version) {
    if (journal->count == 0) {
        return false;
    }
    journal->count -= 1;
    reg_restore(registry, &journal->items[journal->count]);
    *version = registry->version;
    return true;
}
