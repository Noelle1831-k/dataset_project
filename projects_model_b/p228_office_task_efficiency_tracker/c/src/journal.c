#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof(*journal));
}

bool jrn_is_full(const Journal *journal)
{
    return journal->count >= JRN_CAP;
}

int jrn_size(const Journal *journal)
{
    return journal->count;
}

int64_t jrn_push(Journal *journal, int kind, const char *tid,
                 const DomTask *snapshot)
{
    int64_t previous = journal->now;
    JrnRecord *record = &journal->records[journal->count];
    journal->now += 1;
    record->kind = kind;
    memcpy(record->tid, tid, strlen(tid) + 1);
    record->snapshot = *snapshot;
    record->previous = previous;
    journal->count++;
    return journal->now;
}

int64_t jrn_rollback(Journal *journal, Registry *reg, int64_t steps)
{
    int64_t applied = 0;
    while (applied < steps && journal->count > 0) {
        JrnRecord record = journal->records[journal->count - 1];
        journal->count--;
        if (record.kind == JRN_ADD) {
            reg_remove(reg, record.tid);
        } else {
            reg_restore(reg, record.tid, &record.snapshot);
        }
        journal->now = record.previous;
        applied++;
        journal->replays++;
    }
    return applied;
}
