#include "common.h"

void jrn_init(Journal *journal)
{
    journal->depth = 0;
}

int jrn_depth(const Journal *journal)
{
    return journal->depth;
}

StatusCode jrn_push(Journal *journal, Registry *snap)
{
    if (snap == NULL) {
        return ST_OK;
    }
    if (journal->depth >= JOURNAL_LIMIT) {
        free(journal->frames[0]);
        memmove(&journal->frames[0], &journal->frames[1],
                sizeof(Registry *) * (size_t)(JOURNAL_LIMIT - 1));
        journal->depth -= 1;
    }
    journal->frames[journal->depth] = snap;
    journal->depth += 1;
    return ST_OK;
}

Registry *jrn_pop(Journal *journal, int64_t window, int *restored)
{
    Registry *snap = NULL;
    int count = 0;

    while ((int64_t)count < window && journal->depth > 0) {
        Registry *frame = journal->frames[journal->depth - 1];
        journal->depth -= 1;
        count += 1;
        if (snap != NULL) {
            free(snap);
        }
        snap = frame;
    }
    *restored = count;
    return snap;
}

void jrn_clear(Journal *journal)
{
    int index = 0;

    for (index = 0; index < journal->depth; index += 1) {
        free(journal->frames[index]);
        journal->frames[index] = NULL;
    }
    journal->depth = 0;
}
