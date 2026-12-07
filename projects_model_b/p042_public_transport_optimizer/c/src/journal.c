#include "common.h"
void jrn_init(Journal *journal, Registry *registry) {
    journal->depth = 0;
    reg_snapshot(registry, &journal->states[0]);
}
int jrn_commit(Journal *journal, Registry *registry) {
    if (journal->depth + 1 >= MAX_HISTORY) return ST_NO_HISTORY;
    journal->depth += 1;
    reg_snapshot(registry, &journal->states[journal->depth]);
    return ST_OK;
}
int jrn_can_rollback(const Journal *journal, int steps) {
    return steps >= 1 && steps <= journal->depth;
}
int jrn_depth(const Journal *journal) {
    return journal->depth;
}
int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    if (!jrn_can_rollback(journal, steps)) return ST_NO_HISTORY;
    journal->depth -= steps;
    reg_snapshot(&journal->states[journal->depth], registry);
    return ST_OK;
}
