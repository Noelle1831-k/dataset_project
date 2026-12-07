#include "app.h"

static Match build_match(const AddFields *fields) {
    Match record;
    memset(&record, 0, sizeof(record));
    strcpy(record.id, fields->id);
    strcpy(record.sport, fields->sport);
    strcpy(record.player, fields->player);
    record.goals = fields->goals;
    record.assists = fields->assists;
    record.minutes = fields->minutes;
    record.rating = fields->rating;
    return record;
}

const char *apply_add(Store *store, History *history, const AddFields *fields,
                      MutationResult *result) {
    Match record = build_match(fields);
    const char *error = store_add(store, &record);
    if (error != NULL) {
        return error;
    }
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    strcpy(entry.action, "ADD");
    strcpy(entry.id, record.id);
    entry.has_after = true;
    entry.after = record;
    if (!history_push(history, &entry)) {
        store_remove(store, record.id);
        return "NOMEM";
    }
    strcpy(result->action, "ADD");
    strcpy(result->id, record.id);
    return NULL;
}

const char *apply_update(Store *store, History *history, const UpdateFields *fields,
                         MutationResult *result) {
    const Match *found = store_get(store, fields->id);
    if (found == NULL) {
        return "NOT_FOUND";
    }
    Match before = *found;
    Match updated = *found;
    updated.goals = fields->goals;
    updated.assists = fields->assists;
    updated.minutes = fields->minutes;
    updated.rating = fields->rating;
    const char *error = store_replace(store, &updated);
    if (error != NULL) {
        return error;
    }
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    strcpy(entry.action, "UPDATE");
    strcpy(entry.id, fields->id);
    entry.has_before = true;
    entry.before = before;
    entry.has_after = true;
    entry.after = updated;
    if (!history_push(history, &entry)) {
        store_replace(store, &before);
        return "NOMEM";
    }
    strcpy(result->action, "UPDATE");
    strcpy(result->id, fields->id);
    return NULL;
}

const char *apply_delete(Store *store, History *history, const char *id,
                         MutationResult *result) {
    const Match *found = store_get(store, id);
    if (found == NULL) {
        return "NOT_FOUND";
    }
    Match before = *found;
    const char *error = store_remove(store, id);
    if (error != NULL) {
        return error;
    }
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    strcpy(entry.action, "DELETE");
    strcpy(entry.id, id);
    entry.has_before = true;
    entry.before = before;
    if (!history_push(history, &entry)) {
        store_add(store, &before);
        return "NOMEM";
    }
    strcpy(result->action, "DELETE");
    strcpy(result->id, id);
    return NULL;
}

const char *apply_undo(Store *store, History *history, MutationResult *result) {
    HistoryEntry entry;
    if (!history_pop(history, &entry)) {
        return "NO_HISTORY";
    }
    const char *error = NULL;
    if (strcmp(entry.action, "ADD") == 0) {
        error = store_remove(store, entry.id);
    } else if (strcmp(entry.action, "UPDATE") == 0) {
        error = store_replace(store, &entry.before);
    } else if (strcmp(entry.action, "DELETE") == 0) {
        error = store_add(store, &entry.before);
    } else {
        return "NO_HISTORY";
    }
    if (error != NULL) {
        return error;
    }
    strcpy(result->action, entry.action);
    strcpy(result->id, entry.id);
    return NULL;
}
