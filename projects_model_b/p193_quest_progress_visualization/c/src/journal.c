#include "common.h"

void jrn_init(Journal *journal, const State *initial)
{
    journal->length = 0;
    journal->cells[0] = *initial;
    journal->length = 1;
}

bool jrn_can_capture(const Journal *journal)
{
    return journal->length < SNAP_MAX + 1;
}

StatusCode jrn_capture(Journal *journal, const State *state)
{
    if (!jrn_can_capture(journal)) {
        return ST_FULL;
    }
    journal->cells[journal->length] = *state;
    journal->length++;
    return ST_OK;
}

StatusCode jrn_restore(const Journal *journal, int64_t revision, State *out)
{
    if (revision < 0 || revision >= journal->length) {
        return ST_EMPTY;
    }
    *out = journal->cells[revision];
    return ST_OK;
}

void jrn_truncate(Journal *journal, int64_t revision)
{
    if (revision < 0) {
        revision = 0;
    }
    int keep = (int)revision + 1;
    if (keep < journal->length) {
        journal->length = keep;
    }
}

int jrn_length(const Journal *journal)
{
    return journal->length;
}
