#include "common.h"

int jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
    return 1;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->count; ++index) {
        snap_free(&journal->items[index].snap);
    }
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

static bool ensure_journal(Journal *journal) {
    if (journal->count >= journal->capacity) {
        int next = journal->capacity < 8 ? 8 : journal->capacity * 2;
        HistoryEntry *items = (HistoryEntry *)realloc(
            journal->items, (size_t)next * sizeof(HistoryEntry));
        if (items == NULL) {
            return false;
        }
        journal->items = items;
        journal->capacity = next;
    }
    return true;
}

bool jrn_record(Journal *journal, const char *event, const char *id, const Registry *registry) {
    Snapshot snapshot;
    if (!reg_snapshot(registry, &snapshot)) {
        return false;
    }
    if (!ensure_journal(journal)) {
        snap_free(&snapshot);
        return false;
    }
    HistoryEntry *entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->event, sizeof(entry->event), "%s", event);
    snprintf(entry->id, sizeof(entry->id), "%s", id);
    entry->snap = snapshot;
    journal->count += 1;
    return true;
}

bool jrn_rollback(Journal *journal, int steps, Snapshot *restored) {
    if (steps < 1 || steps > journal->count) {
        return false;
    }
    for (int count = 0; count < steps; ++count) {
        HistoryEntry *entry = &journal->items[journal->count - 1];
        if (count == steps - 1) {
            *restored = entry->snap;
        } else {
            snap_free(&entry->snap);
        }
        journal->count -= 1;
    }
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
