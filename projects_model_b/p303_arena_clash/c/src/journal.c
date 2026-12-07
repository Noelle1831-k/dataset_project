#include "common.h"

void jrn_init(Journal *journal)
{
    journal->count = 0;
    journal->event_count = 0;
}

void jrn_record(Journal *journal)
{
    journal->event_count++;
}

bool jrn_push(Journal *journal, const Registry *registry,
              const DomCounters *counters)
{
    JournalSnapshot *snapshot;
    size_t i;

    if (journal->count >= AD_MAX_JOURNAL) {
        return false;
    }
    snapshot = &journal->snapshots[journal->count];
    snapshot->player_count = registry->count;
    snapshot->counters = *counters;
    snapshot->log_len = journal->event_count;
    for (i = 0; i < registry->count; i++) {
        dom_clone(&snapshot->players[i], &registry->players[i]);
    }
    journal->count++;
    return true;
}

bool jrn_rewind(Journal *journal, int steps, JournalSnapshot **snapshot)
{
    JournalSnapshot *selected = NULL;
    int i;

    if (steps < 1 || (size_t)steps > journal->count) {
        return false;
    }
    for (i = 0; i < steps; i++) {
        journal->count--;
        selected = &journal->snapshots[journal->count];
    }
    journal->event_count = selected->log_len;
    jrn_record(journal);
    *snapshot = selected;
    return true;
}

size_t jrn_history_size(const Journal *journal)
{
    return journal->event_count;
}
