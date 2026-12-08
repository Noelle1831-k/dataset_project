#include "common.h"

bool jrn_record(Journal *journal, const Athlete *athlete, const char *plan_id)
{
    if (journal->count >= MAX_JOURNAL) {
        return false;
    }
    Snapshot *snapshot = &journal->entries[journal->count];
    memset(snapshot, 0, sizeof(*snapshot));
    snprintf(snapshot->athlete_id, sizeof(snapshot->athlete_id), "%s", athlete->id);
    snprintf(snapshot->plan_id, sizeof(snapshot->plan_id), "%s", plan_id);
    snapshot->total = athlete->total;
    snapshot->fatigue = athlete->fatigue;
    snapshot->completed = athlete->completed;
    snapshot->used = false;
    journal->count++;
    return true;
}

int jrn_take_last(Journal *journal, const char *athlete_id, int steps,
                  Snapshot *out, int cap)
{
    int selected = 0;
    for (int i = journal->count - 1; i >= 0 && selected < steps && selected < cap; i--) {
        Snapshot *snapshot = &journal->entries[i];
        if (strcmp(snapshot->athlete_id, athlete_id) == 0 && !snapshot->used) {
            snapshot->used = true;
            out[selected] = *snapshot;
            selected++;
        }
    }
    return selected;
}

void jrn_replay(Athlete *athlete, const Snapshot *snapshots, int count,
                Registry *registry)
{
    for (int i = 0; i < count; i++) {
        const Snapshot *snapshot = &snapshots[i];
        athlete->total = snapshot->total;
        athlete->fatigue = snapshot->fatigue;
        athlete->completed = snapshot->completed;
        Plan *plan = reg_find_plan(registry, snapshot->plan_id);
        if (plan != NULL) {
            plan->status = PLAN_PENDING;
            plan->score = 0;
        }
    }
}
