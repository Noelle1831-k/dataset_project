#include "app.hpp"

std::string add_entry(Store &store, History &history, const std::string &entry_id,
                      const std::string &category, int minutes) {
    if (store.contains(entry_id)) {
        return "ERR DUP";
    }
    if (!store.put(entry_id, category, minutes)) {
        return "ERR FULL";
    }
    record(history, entry_id, "", 0, false);
    return "OK ADD " + entry_id;
}

std::string update_entry(Store &store, History &history, const std::string &entry_id,
                         const std::string &category, int minutes) {
    Entry *current = store.find(entry_id);
    if (current == nullptr) {
        return "ERR NOID";
    }
    std::string previous_category = current->category;
    int previous_minutes = current->minutes;
    if (!store.put(entry_id, category, minutes)) {
        return "ERR FULL";
    }
    record(history, entry_id, previous_category, previous_minutes, true);
    return "OK UPDATE " + entry_id;
}

std::string delete_entry(Store &store, History &history, const std::string &entry_id) {
    Entry *current = store.find(entry_id);
    if (current == nullptr) {
        return "ERR NOID";
    }
    record(history, entry_id, current->category, current->minutes, true);
    store.remove(entry_id);
    return "OK DEL " + entry_id;
}
