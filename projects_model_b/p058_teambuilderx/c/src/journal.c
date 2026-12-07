#include "common.h"

void jrn_init(Journal *journal)
{
    journal->depth = 0;
}

bool jrn_record(Journal *journal, const Registry *registry)
{
    if (journal->depth >= MAX_JOURNAL) {
        return false;
    }
    reg_snapshot(registry, &journal->snapshots[journal->depth]);
    journal->depth++;
    return true;
}

int jrn_depth(const Journal *journal)
{
    return journal->depth;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t count)
{
    if (count < 1 || count > (int64_t)journal->depth) {
        return ST_RANGE;
    }
    int keep = journal->depth - (int)count;
    reg_restore(registry, &journal->snapshots[keep]);
    journal->depth = keep;
    return ST_OK;
}
