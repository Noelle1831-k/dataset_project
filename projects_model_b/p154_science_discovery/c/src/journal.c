#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

bool jrn_record(Journal *journal, Registry *registry, const Entity *entity) {
    int index = reg_index(registry, entity->id);
    if (index < 0 || journal->depth[index] >= JOURNAL_CAP) return false;
    journal->stack[index][journal->depth[index]] = *entity;
    journal->depth[index] += 1;
    return true;
}

bool jrn_restore(Journal *journal, Registry *registry, const char *id, Entity *out) {
    int index = reg_index(registry, id);
    if (index < 0 || journal->depth[index] <= 0) return false;
    journal->depth[index] -= 1;
    *out = journal->stack[index][journal->depth[index]];
    return true;
}

int jrn_depth(const Journal *journal, const Registry *registry, const char *id) {
    int index = reg_index(registry, id);
    return index < 0 ? 0 : journal->depth[index];
}
