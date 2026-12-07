#include "common.h"

static char *copy_text(const char *text) {
    size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) return NULL;
    memcpy(copy, text, length + 1);
    return copy;
}

StatusCode jrn_init(Journal *journal, const char *initial) {
    memset(journal, 0, sizeof(Journal));
    journal->snapshots[0] = copy_text(initial);
    if (journal->snapshots[0] == NULL) return ST_LIMIT;
    journal->count = 1;
    return ST_OK;
}

int64_t jrn_revision(const Journal *journal) {
    return (int64_t)journal->count - 1;
}

StatusCode jrn_record(Journal *journal, const char *snapshot, const char *event,
                      int64_t *revision) {
    if (journal->count >= TM_MAX_SNAPSHOTS) return ST_LIMIT;
    char *snapshot_copy = copy_text(snapshot);
    char *event_copy = copy_text(event);
    if (snapshot_copy == NULL || event_copy == NULL) {
        free(snapshot_copy);
        free(event_copy);
        return ST_LIMIT;
    }
    int slot = journal->count;
    journal->snapshots[slot] = snapshot_copy;
    journal->events[slot - 1] = event_copy;
    journal->count += 1;
    *revision = (int64_t)slot;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, int64_t steps, char **snapshot,
                        int64_t *revision) {
    int64_t depth = (int64_t)journal->count - 1;
    if (depth == 0) return ST_EMPTY;
    if (steps > depth) return ST_RANGE;
    int target = (int)(depth - steps);
    *snapshot = journal->snapshots[target];
    for (int index = target + 1; index < journal->count; index += 1) {
        free(journal->snapshots[index]);
    }
    for (int index = target; index < journal->count - 1; index += 1) {
        free(journal->events[index]);
    }
    journal->count = target + 1;
    *revision = (int64_t)target;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->count; index += 1) {
        free(journal->snapshots[index]);
    }
    for (int index = 0; index < journal->count - 1; index += 1) {
        free(journal->events[index]);
    }
    journal->count = 0;
}
