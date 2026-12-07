#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_record(Journal *journal, const char *action, const char *song_id, const Song *before) {
    Change *slot;
    if (journal->count >= JRN_CAP) {
        memmove(&journal->changes[0], &journal->changes[1],
                sizeof(Change) * (size_t)(JRN_CAP - 1));
        journal->count = JRN_CAP - 1;
    }
    slot = &journal->changes[journal->count];
    snprintf(slot->action, sizeof(slot->action), "%s", action);
    snprintf(slot->song_id, sizeof(slot->song_id), "%s", song_id);
    slot->has_before = before != NULL;
    if (before != NULL) slot->before = *before;
    journal->count += 1;
}

int jrn_remaining(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_replay(Journal *journal, Registry *registry, int steps) {
    int reverted = 0;
    if (steps < 1 || steps > journal->count) return ST_ROLLBACK_RANGE;
    while (reverted < steps) {
        Change event = journal->changes[journal->count - 1];
        journal->count -= 1;
        if (strcmp(event.action, "REGISTER") == 0) {
            Song discarded;
            reg_remove(registry, event.song_id, &discarded);
        } else if (strcmp(event.action, "REMOVE") == 0 ||
                   strcmp(event.action, "UPDATE") == 0) {
            if (!event.has_before) return ST_INTERNAL;
            if (!reg_put(registry, &event.before)) {
                if (reg_find(registry, event.song_id) == NULL) return ST_INTERNAL;
            }
        } else {
            return ST_INTERNAL;
        }
        reverted += 1;
    }
    return ST_OK;
}
