#include "app.h"

void history_record_profile(Store *store, const Profile *spec, int existed, const Profile *old_profile) {
    if (store->history_count >= MAX_HISTORY) {
        return;
    }
    HistoryEntry *entry = &store->history[store->history_count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = 1;
    strcpy(entry->uid, spec->uid);
    entry->existed = existed;
    if (old_profile != NULL) {
        entry->old_profile = *old_profile;
    }
    store->history_count += 1;
}

void history_record_add(Store *store, const char *eid) {
    if (store->history_count >= MAX_HISTORY) {
        return;
    }
    HistoryEntry *entry = &store->history[store->history_count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = 2;
    strcpy(entry->eid, eid);
    store->history_count += 1;
}

void history_record_log(Store *store, const Log *log) {
    if (store->history_count >= MAX_HISTORY) {
        return;
    }
    HistoryEntry *entry = &store->history[store->history_count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = 3;
    entry->log = *log;
    store->history_count += 1;
}

int history_undo_last(Store *store, const char **kind, const char **error) {
    if (store->history_count == 0) {
        *error = "NO_HISTORY";
        return 0;
    }
    store->history_count -= 1;
    HistoryEntry *entry = &store->history[store->history_count];
    if (entry->kind == 1) {
        *kind = "PROFILE";
        if (entry->existed) {
            store_put_profile(store, &entry->old_profile);
        } else {
            store_remove_profile(store, entry->uid);
        }
        return 1;
    }
    if (entry->kind == 2) {
        *kind = "ADD";
        store_remove_exercise(store, entry->eid);
        return 1;
    }
    if (entry->kind == 3) {
        *kind = "LOG";
        store_remove_matching_log(store, &entry->log);
        return 1;
    }
    *error = "NO_HISTORY";
    return 0;
}
