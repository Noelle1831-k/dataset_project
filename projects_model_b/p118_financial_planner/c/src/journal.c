#include "common.h"

void jrn_init(Journal *journal, Registry *registry)
{
    memset(journal, 0, sizeof(*journal));
    journal->registry = registry;
}

void jrn_free(Journal *journal)
{
    free(journal->records);
    journal->records = NULL;
    journal->count = 0;
    journal->cap = 0;
}

void jrn_record(Journal *journal, const JournalRecord *item)
{
    if (journal->count == journal->cap) {
        int next = journal->cap == 0 ? 32 : journal->cap * 2;
        JournalRecord *fresh = realloc(journal->records,
                                       (size_t)next * sizeof(JournalRecord));
        if (fresh == NULL) {
            return;
        }
        journal->records = fresh;
        journal->cap = next;
    }
    journal->records[journal->count] = *item;
    journal->count++;
}

int jrn_depth(const Journal *journal)
{
    return journal->count;
}

long long jrn_rollback(Journal *journal, long long requested)
{
    long long undone = 0;
    while (undone < requested && journal->count > 0) {
        JournalRecord item = journal->records[--journal->count];
        reg_restore(journal->registry, &item);
        undone++;
    }
    return undone;
}
