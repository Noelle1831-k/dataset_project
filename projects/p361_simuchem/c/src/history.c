#include "app.h"

void history_init(History *hist) {
    hist->count = 0;
    hist->limit = HISTORY_LIMIT;
}

void history_clear(History *hist) {
    hist->count = 0;
}

int history_depth(const History *hist) {
    return hist->count;
}

static void push_entry(History *hist, const HistoryEntry *entry) {
    if (hist->count >= hist->limit) {
        int j = 0;
        while (j + 1 < hist->count) {
            hist->entries[j] = hist->entries[j + 1];
            j += 1;
        }
        hist->count -= 1;
    }
    hist->entries[hist->count] = *entry;
    hist->count += 1;
}

void record_species_change(History *hist, const char *sid, const Species *previous) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = 0;
    strcpy(entry.sid, sid);
    entry.has_previous = 0;
    if (previous != NULL) {
        entry.has_previous = 1;
        entry.previous = *previous;
    }
    push_entry(hist, &entry);
}

void record_run_change(History *hist, const RunRecord *rec) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = 1;
    entry.run_id = rec->run_id;
    push_entry(hist, &entry);
}

bool undo_last(Store *st, History *hist, char *kind) {
    if (hist->count == 0) {
        return false;
    }
    HistoryEntry entry = hist->entries[hist->count - 1];
    hist->count -= 1;
    if (entry.kind == 1) {
        RunRecord removed;
        if (!pop_run(st, &removed)) {
            return false;
        }
        strcpy(kind, "RUN");
        return true;
    }
    if (entry.has_previous) {
        put_species(st, &entry.previous);
    } else {
        remove_species(st, entry.sid);
    }
    strcpy(kind, "SPECIES");
    return true;
}
