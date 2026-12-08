#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof(*journal));
}

bool jrn_record(Journal *journal, const Company *company)
{
    if (journal->depth >= MAX_SNAPSHOTS) {
        return false;
    }
    journal->snapshots[journal->depth] = *company;
    journal->depth++;
    return true;
}

bool jrn_can_undo(const Journal *journal, size_t n)
{
    return n >= 1 && n <= journal->depth;
}

bool jrn_rollback(Journal *journal, size_t n, Company *out)
{
    size_t base;
    if (!jrn_can_undo(journal, n)) {
        return false;
    }
    base = journal->depth - n;
    *out = journal->snapshots[base];
    journal->depth = base;
    return true;
}
