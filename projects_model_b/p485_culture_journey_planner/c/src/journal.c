#include "common.h"
static int jrn_reserve(Journal *journal)
{
    int next;
    Snapshot *grown;
    if (journal->count >= journal->capacity) {
        next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        grown = (Snapshot *)realloc(journal->snaps, sizeof(Snapshot) * (size_t)next);
        if (grown == NULL) {
            return 0;
        }
        journal->snaps = grown;
        journal->capacity = next;
    }
    return 1;
}
void jrn_init(Journal *journal)
{
    journal->snaps = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
void jrn_free(Journal *journal)
{
    int i;
    for (i = 0; i < journal->count; ++i) {
        free(journal->snaps[i].items);
    }
    free(journal->snaps);
    jrn_init(journal);
}
void jrn_seed(Registry *registry, Journal *journal)
{
    int i;
    for (i = 0; i < journal->count; ++i) {
        free(journal->snaps[i].items);
    }
    journal->count = 0;
    if (jrn_reserve(journal)) {
        reg_snapshot(registry, &journal->snaps[0]);
        journal->count = 1;
    }
}
void jrn_record(Registry *registry, Journal *journal)
{
    if (jrn_reserve(journal)) {
        reg_snapshot(registry, &journal->snaps[journal->count]);
        journal->count++;
    }
}
int jrn_depth(const Journal *journal)
{
    return journal->count - 1;
}
int jrn_rollback(Registry *registry, Journal *journal, int64_t steps, int *new_size)
{
    int keep;
    int i;
    if (steps < 0 || steps > jrn_depth(journal)) {
        return 0;
    }
    keep = journal->count - (int)steps;
    reg_restore(registry, &journal->snaps[keep - 1]);
    for (i = keep; i < journal->count; ++i) {
        free(journal->snaps[i].items);
    }
    journal->count = keep;
    *new_size = reg_size(registry);
    return 1;
}
