#include "app.hpp"

int History::size() const {
    return static_cast<int>(records.size());
}

void History::push(const HistoryRecord &payload) {
    if (static_cast<int>(records.size()) >= MAX_HISTORY) {
        records.erase(records.begin());
    }
    records.push_back(payload);
}

bool History::pop(HistoryRecord &out) {
    if (records.empty()) {
        return false;
    }
    out = records.back();
    records.pop_back();
    return true;
}

void record(History &history, const std::string &entry_id, const std::string &prev_category,
            int prev_minutes, bool had_prev) {
    HistoryRecord payload;
    payload.entry_id = entry_id;
    payload.prev_category = prev_category;
    payload.prev_minutes = prev_minutes;
    payload.had_prev = had_prev;
    history.push(payload);
}

std::string undo_last(Store &store, History &history, std::string &entry_id) {
    HistoryRecord payload;
    if (!history.pop(payload)) {
        entry_id = "";
        return "ERR EMPTY";
    }
    entry_id = payload.entry_id;
    if (payload.had_prev) {
        if (store.count() >= MAX_ENTRIES && !store.contains(payload.entry_id)) {
            return "ERR FULL";
        }
        store.put(payload.entry_id, payload.prev_category, payload.prev_minutes);
        return "OK";
    }
    store.remove(payload.entry_id);
    return "OK";
}
