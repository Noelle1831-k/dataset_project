#include "app.hpp"

static HistoryEntry make_entry(const std::string &action, const std::string &ident,
                               const std::string &field, int old_value, bool has_snapshot) {
    HistoryEntry entry;
    entry.action = action;
    entry.ident = ident;
    entry.field = field;
    entry.old_value = old_value;
    entry.has_snapshot = has_snapshot;
    return entry;
}

void history_record_add(History &history, const std::string &ident) {
    history.entries.push_back(make_entry("ADD", ident, "", 0, false));
    if (history.entries.size() > static_cast<std::size_t>(HISTORY_LIMIT)) {
        history.entries.erase(history.entries.begin());
    }
}

void history_record_update(History &history, const std::string &ident,
                           const std::string &field, int old_value) {
    history.entries.push_back(make_entry("UPDATE", ident, field, old_value, false));
    if (history.entries.size() > static_cast<std::size_t>(HISTORY_LIMIT)) {
        history.entries.erase(history.entries.begin());
    }
}

void history_record_delete(History &history, const Item &item) {
    HistoryEntry entry = make_entry("DEL", item.ident, "", 0, true);
    entry.snapshot = item;
    history.entries.push_back(entry);
    if (history.entries.size() > static_cast<std::size_t>(HISTORY_LIMIT)) {
        history.entries.erase(history.entries.begin());
    }
}

bool history_undo(History &history, Store &store, std::string &action, std::string &ident) {
    if (history.entries.empty()) {
        return false;
    }
    HistoryEntry entry = history.entries.back();
    history.entries.pop_back();
    action = entry.action;
    ident = entry.ident;
    if (entry.action == "ADD") {
        Item discarded;
        store_erase(store, entry.ident, discarded);
    } else if (entry.action == "DEL") {
        if (entry.has_snapshot) {
            store_insert(store, entry.snapshot);
        }
    } else if (entry.action == "UPDATE") {
        Item *target = store_get_mut(store, entry.ident);
        if (target != NULL) {
            if (entry.field == "loc") {
                target->loc = entry.old_value;
            } else if (entry.field == "cx") {
                target->cx = entry.old_value;
            } else if (entry.field == "dup") {
                target->dup = entry.old_value;
            } else if (entry.field == "cov") {
                target->cov = entry.old_value;
            } else if (entry.field == "style") {
                target->style = entry.old_value;
            }
        }
    }
    return true;
}
