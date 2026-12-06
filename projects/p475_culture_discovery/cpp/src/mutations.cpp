#include "app.hpp"

std::string addEntry(Store &store, History &history, const Entry &entry) {
    if (storeExists(store, entry.id)) {
        return "DUPLICATE";
    }
    if (storeFull(store)) {
        return "FULL";
    }
    storeInsert(store, entry);
    recordAction(history, "ADD", entry.id, nullptr, false);
    return "";
}

std::string updateEntry(Store &store, History &history, const std::string &id,
                        const std::string &field, const std::string &value) {
    Entry *entry = storeGet(store, id);
    if (entry == nullptr) {
        return "NOT_FOUND";
    }
    if (!isField(field)) {
        return "BAD_FIELD";
    }
    long long number = 0;
    Entry before = *entry;
    if (field == "title") {
        if (!validTitle(value)) {
            return "BAD_TITLE";
        }
        entry->title = value;
    } else if (field == "region") {
        if (!validRegion(value)) {
            return "BAD_REGION";
        }
        entry->region = value;
    } else if (field == "kind") {
        if (!isKind(value)) {
            return "BAD_KIND";
        }
        entry->kind = value;
    } else if (field == "quality" || field == "popularity") {
        IntResult parsed = parseQuality(value);
        if (!parsed.ok) {
            return parsed.code;
        }
        number = parsed.value;
        if (field == "quality") {
            entry->quality = number;
        } else {
            entry->popularity = number;
        }
    } else if (field == "visits") {
        IntResult parsed = parseVisits(value);
        if (!parsed.ok) {
            return parsed.code;
        }
        entry->visits = parsed.value;
    }
    recordAction(history, "UPDATE", id, &before, true);
    return "";
}

std::string deleteEntry(Store &store, History &history, const std::string &id) {
    Entry removed;
    if (!storeRemove(store, id, removed)) {
        return "NOT_FOUND";
    }
    recordAction(history, "DELETE", id, &removed, true);
    return "";
}

bool undoEntry(Store &store, History &history, Action &record) {
    return undoLast(store, history, record);
}
