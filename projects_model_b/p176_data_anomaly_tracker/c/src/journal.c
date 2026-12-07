#include "common.h"

void jrn_init(Journal *journal) {
    journal->snapshots = NULL;
    journal->actions = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_clear(Journal *journal) {
    for (size_t index = 0; index < journal->len; ++index) reg_clear(&journal->snapshots[index]);
    free(journal->snapshots);
    free(journal->actions);
    jrn_init(journal);
}

static StatusCode jrn_reserve(Journal *journal) {
    if (journal->len < journal->cap) return ST_OK;
    size_t next = journal->cap == 0 ? 4 : journal->cap * 2;
    Registry *grown = realloc(journal->snapshots, next * sizeof(Registry));
    if (grown == NULL) return ST_BAD_ARG;
    journal->snapshots = grown;
    char (*labels)[16] = realloc(journal->actions, next * 16);
    if (labels == NULL) return ST_BAD_ARG;
    journal->actions = labels;
    journal->cap = next;
    return ST_OK;
}

StatusCode jrn_record(Journal *journal, const Registry *registry, const char *action) {
    StatusCode status = jrn_reserve(journal);
    if (status != ST_OK) return status;
    status = reg_clone(registry, &journal->snapshots[journal->len]);
    if (status != ST_OK) return status;
    snprintf(journal->actions[journal->len], 16, "%s", action);
    ++journal->len;
    return ST_OK;
}

size_t jrn_depth(const Journal *journal) {
    return journal->len;
}

const char *jrn_last_action(const Journal *journal) {
    return journal->len == 0 ? "NONE" : journal->actions[journal->len - 1];
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, i64 steps, i64 *remaining) {
    if (steps < 1) return ST_BAD_ARG;
    if (journal->len == 0) return ST_EMPTY;
    if ((size_t)steps > journal->len) return ST_BAD_ARG;
    size_t target = journal->len - (size_t)steps;
    for (size_t index = target; index < journal->len; ++index) reg_clear(&journal->snapshots[index]);
    if (target == 0) {
        reg_clear(registry);
    } else {
        reg_restore(registry, &journal->snapshots[target - 1]);
    }
    journal->len = target;
    *remaining = (i64)journal->len;
    return ST_OK;
}
