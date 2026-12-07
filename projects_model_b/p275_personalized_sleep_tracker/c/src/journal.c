#include "common.h"

void jrn_capture(Journal *journal, const Registry *registry) {
    if (journal->count >= MAX_SNAPS) return;
    reg_copy(&journal->snaps[journal->count].state, registry);
    journal->count += 1;
}

bool jrn_available(const Journal *journal, int version) {
    return version >= 0 && version < journal->count;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

void jrn_init(Journal *journal, Registry *registry) {
    memset(journal, 0, sizeof(*journal));
    jrn_capture(journal, registry);
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps, int *version) {
    int target = registry->version - (int)steps;
    if (!jrn_available(journal, target)) return ST_ROLLBACK;
    reg_copy(registry, &journal->snaps[target].state);
    journal->count = target + 1;
    *version = target;
    return ST_OK;
}
