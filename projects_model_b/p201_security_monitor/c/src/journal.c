#include "common.h"

static int jrn_reserve(Journal *journal, int need) {
    if (need <= journal->capacity) {
        return 1;
    }
    int next = journal->capacity > 0 ? journal->capacity * 2 : 8;
    while (next < need) {
        next *= 2;
    }
    Snapshot *grown = (Snapshot *)realloc(journal->items, (size_t)next * sizeof(Snapshot));
    if (grown == NULL) {
        return 0;
    }
    journal->items = grown;
    journal->capacity = next;
    return 1;
}

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->count; index++) {
        snap_free(&journal->items[index]);
    }
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_record(Journal *journal, const char *action, const char *id, const Snapshot *snap) {
    if (!jrn_reserve(journal, journal->count + 1)) {
        return;
    }
    Snapshot *entry = &journal->items[journal->count];
    memset(entry, 0, sizeof *entry);
    entry->count = snap->count;
    if (snap->count > 0) {
        entry->flows = (Flow *)malloc((size_t)snap->count * sizeof(Flow));
        if (entry->flows == NULL) {
            entry->count = 0;
            return;
        }
        memcpy(entry->flows, snap->flows, (size_t)snap->count * sizeof(Flow));
    }
    snprintf(entry->action, sizeof entry->action, "%s", action);
    snprintf(entry->id, sizeof entry->id, "%s", id);
    journal->count++;
}

int jrn_depth(const Journal *journal) { return journal->count; }

StatusCode jrn_rollback(Journal *journal, Snapshot *out) {
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    journal->count--;
    *out = journal->items[journal->count];
    memset(&journal->items[journal->count], 0, sizeof(Snapshot));
    return ST_OK;
}
