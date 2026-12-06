#include "app.h"

const char *add_entry(Store *store, History *history, const char *id,
                      const char *title, const char *region, const char *kind,
                      long long quality, long long popularity,
                      long long visits) {
    Entry entry;
    if (store_exists(store, id)) {
        return "DUPLICATE";
    }
    if (store_full(store)) {
        return "FULL";
    }
    copy_text(entry.id, sizeof(entry.id), id);
    copy_text(entry.title, sizeof(entry.title), title);
    copy_text(entry.region, sizeof(entry.region), region);
    copy_text(entry.kind, sizeof(entry.kind), kind);
    entry.quality = quality;
    entry.popularity = popularity;
    entry.visits = visits;
    store_insert(store, &entry);
    record_action(history, "ADD", id, NULL, false);
    return NULL;
}

const char *update_entry(Store *store, History *history, const char *id,
                         const char *field, const char *value) {
    Entry *entry = store_get(store, id);
    Entry before;
    IntResult parsed;
    if (entry == NULL) {
        return "NOT_FOUND";
    }
    if (!is_field(field)) {
        return "BAD_FIELD";
    }
    before = *entry;
    if (strcmp(field, "title") == 0) {
        if (!valid_title(value)) {
            return "BAD_TITLE";
        }
        copy_text(entry->title, sizeof(entry->title), value);
    } else if (strcmp(field, "region") == 0) {
        if (!valid_region(value)) {
            return "BAD_REGION";
        }
        copy_text(entry->region, sizeof(entry->region), value);
    } else if (strcmp(field, "kind") == 0) {
        if (!is_kind(value)) {
            return "BAD_KIND";
        }
        copy_text(entry->kind, sizeof(entry->kind), value);
    } else if (strcmp(field, "quality") == 0) {
        parsed = parse_quality(value);
        if (!parsed.ok) {
            return parsed.code;
        }
        entry->quality = parsed.value;
    } else if (strcmp(field, "popularity") == 0) {
        parsed = parse_quality(value);
        if (!parsed.ok) {
            return parsed.code;
        }
        entry->popularity = parsed.value;
    } else if (strcmp(field, "visits") == 0) {
        parsed = parse_visits(value);
        if (!parsed.ok) {
            return parsed.code;
        }
        entry->visits = parsed.value;
    }
    record_action(history, "UPDATE", id, &before, true);
    return NULL;
}

const char *delete_entry(Store *store, History *history, const char *id) {
    Entry removed;
    if (!store_remove(store, id, &removed)) {
        return "NOT_FOUND";
    }
    record_action(history, "DELETE", id, &removed, true);
    return NULL;
}

bool undo_entry(Store *store, History *history, Action *record) {
    return undo_last(store, history, record);
}
