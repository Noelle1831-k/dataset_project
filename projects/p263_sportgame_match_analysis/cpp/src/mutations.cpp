#include "app.hpp"

MutationResult apply_add(Store &store, History &history, const AddFields &fields) {
    Match record;
    record.id = fields.id;
    record.sport = fields.sport;
    record.player = fields.player;
    record.goals = fields.goals;
    record.assists = fields.assists;
    record.minutes = fields.minutes;
    record.rating = fields.rating;
    store.add(record);
    HistoryEntry entry;
    entry.action = "ADD";
    entry.id = record.id;
    entry.has_before = false;
    entry.has_after = true;
    entry.after = record;
    history.push(entry);
    MutationResult result;
    result.action = "ADD";
    result.id = record.id;
    return result;
}

MutationResult apply_update(Store &store, History &history, const UpdateFields &fields) {
    const Match *found = store.get(fields.id);
    if (found == nullptr) {
        throw AppError("NOT_FOUND");
    }
    Match before = *found;
    Match updated = *found;
    updated.goals = fields.goals;
    updated.assists = fields.assists;
    updated.minutes = fields.minutes;
    updated.rating = fields.rating;
    store.replace(updated);
    HistoryEntry entry;
    entry.action = "UPDATE";
    entry.id = fields.id;
    entry.has_before = true;
    entry.before = before;
    entry.has_after = true;
    entry.after = updated;
    history.push(entry);
    MutationResult result;
    result.action = "UPDATE";
    result.id = fields.id;
    return result;
}

MutationResult apply_delete(Store &store, History &history, const std::string &id) {
    const Match *found = store.get(id);
    if (found == nullptr) {
        throw AppError("NOT_FOUND");
    }
    Match before = *found;
    store.remove(id);
    HistoryEntry entry;
    entry.action = "DELETE";
    entry.id = id;
    entry.has_before = true;
    entry.before = before;
    entry.has_after = false;
    history.push(entry);
    MutationResult result;
    result.action = "DELETE";
    result.id = id;
    return result;
}

MutationResult apply_undo(Store &store, History &history) {
    HistoryEntry entry;
    if (!history.pop(entry)) {
        throw AppError("NO_HISTORY");
    }
    if (entry.action == "ADD") {
        store.remove(entry.id);
    } else if (entry.action == "UPDATE") {
        store.replace(entry.before);
    } else if (entry.action == "DELETE") {
        store.add(entry.before);
    } else {
        throw AppError("NO_HISTORY");
    }
    MutationResult result;
    result.action = entry.action;
    result.id = entry.id;
    return result;
}
