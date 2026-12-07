#include "common.h"

static bool journal_reserve(Journal *log, int wanted)
{
    Snapshot *grown = NULL;
    int capacity = 0;
    if (wanted <= log->cap) {
        return true;
    }
    capacity = log->cap > 0 ? log->cap : 8;
    while (capacity < wanted) {
        capacity *= 2;
    }
    grown = (Snapshot *)realloc(log->entries, (size_t)capacity * sizeof(Snapshot));
    if (grown == NULL) {
        return false;
    }
    log->entries = grown;
    log->cap = capacity;
    return true;
}

StatusCode jrn_init(Journal *log)
{
    log->entries = NULL;
    log->len = 0;
    log->cap = 0;
    log->seq = 0;
    if (!journal_reserve(log, 8)) {
        return ST_RANGE;
    }
    log->entries[0].seq = 0;
    snprintf(log->entries[0].kind, sizeof(log->entries[0].kind), "%s", "INIT");
    log->entries[0].state.count = 0;
    log->len = 1;
    return ST_OK;
}

StatusCode jrn_record(Journal *log, const char *kind, const Registry *reg)
{
    Snapshot *slot = NULL;
    if (!journal_reserve(log, log->len + 1)) {
        return ST_RANGE;
    }
    slot = &log->entries[log->len];
    reg_snapshot(reg, &slot->state);
    snprintf(slot->kind, sizeof(slot->kind), "%s", kind);
    log->seq += 1;
    slot->seq = log->seq;
    log->len += 1;
    return ST_OK;
}

int jrn_depth(const Journal *log)
{
    return log->len - 1;
}

StatusCode jrn_rollback(Journal *log, int steps, Registry *reg, int *remaining)
{
    int index = 0;
    if (steps < 1 || steps > jrn_depth(log)) {
        return ST_RANGE;
    }
    index = log->len - 1 - steps;
    reg_restore(reg, &log->entries[index].state);
    log->len = index + 1;
    log->seq = log->entries[index].seq;
    *remaining = reg_count(reg);
    return ST_OK;
}

void jrn_free(Journal *log)
{
    free(log->entries);
    log->entries = NULL;
    log->len = 0;
    log->cap = 0;
}
