#include "common.h"

void jrn_init(Journal *journal)
{
    journal->n = 0;
}

bool jrn_record(Journal *journal, const Entry *entry)
{
    if (journal->n >= MAX_JOURNAL) {
        return false;
    }
    journal->items[journal->n] = *entry;
    journal->n += 1;
    return true;
}

int64_t jrn_available(const Journal *journal)
{
    return (int64_t)journal->n;
}

bool jrn_drop_last(Journal *journal, int64_t n)
{
    if (n <= 0 || n > (int64_t)journal->n) {
        return false;
    }
    journal->n -= (int)n;
    return true;
}

int64_t jrn_replay(Journal *journal, Registry *registry)
{
    int index;
    int64_t applied = 0;
    reg_reset(registry);
    for (index = 0; index < journal->n; index += 1) {
        ops_apply(registry, &journal->items[index]);
        applied += 1;
    }
    return applied;
}
