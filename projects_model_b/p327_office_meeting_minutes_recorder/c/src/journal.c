#include "common.h"

void jrn_init(Journal *journal)
{
    journal->used = 0;
}

bool jrn_record(Journal *journal, const char *id, const Record *snapshot)
{
    Snapshot *slot;
    if (journal->used >= MAX_SNAPSHOTS || strlen(id) > 16) {
        return false;
    }
    slot = &journal->slots[journal->used];
    strcpy(slot->id, id);
    slot->exists = snapshot != NULL;
    slot->active = true;
    if (snapshot != NULL) {
        slot->record = *snapshot;
    }
    journal->used += 1;
    return true;
}

static Snapshot *jrn_latest(Journal *journal, const char *id)
{
    int index;
    for (index = journal->used - 1; index >= 0; --index) {
        if (journal->slots[index].active && strcmp(journal->slots[index].id, id) == 0) {
            return &journal->slots[index];
        }
    }
    return NULL;
}

int jrn_depth(const Journal *journal, const char *id)
{
    int index;
    int count = 0;
    for (index = 0; index < journal->used; ++index) {
        if (journal->slots[index].active && strcmp(journal->slots[index].id, id) == 0) {
            count += 1;
        }
    }
    return count;
}

int jrn_consume(Journal *journal, const char *id, int steps, Snapshot out[10])
{
    int found = 0;
    if (steps < 1 || steps > 10 || steps > jrn_depth(journal, id)) {
        return 0;
    }
    while (found < steps) {
        Snapshot *latest = jrn_latest(journal, id);
        if (latest == NULL) {
            break;
        }
        out[found] = *latest;
        latest->active = false;
        found += 1;
    }
    return found;
}

int jrn_snapshot_total(const Journal *journal)
{
    int index;
    int count = 0;
    for (index = 0; index < journal->used; ++index) {
        if (journal->slots[index].active) {
            count += 1;
        }
    }
    return count;
}
