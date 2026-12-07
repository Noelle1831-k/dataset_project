#include "app.hpp"

using namespace std;

History::History() {
    limit_ = HISTORY_LIMIT;
}

int History::depth() const {
    return static_cast<int>(entries_.size());
}

bool History::record(const string &action, const Vehicle *vehicle) {
    if (action != "ADD" && action != "UPDATE" && action != "DEL") {
        return false;
    }
    if (static_cast<int>(entries_.size()) >= limit_) {
        entries_.erase(entries_.begin());
    }
    HistoryEntry entry;
    entry.action = action;
    if (vehicle != nullptr) {
        entry.vehicle = *vehicle;
    }
    entries_.push_back(entry);
    return true;
}

string History::undo(Store &store) {
    if (entries_.empty()) {
        return "ERR EMPTY_HISTORY";
    }
    HistoryEntry entry = entries_.back();
    entries_.pop_back();
    if (entry.action == "ADD") {
        store.remove(entry.vehicle.id, entry.vehicle);
        return "OK UNDO ADD " + entry.vehicle.id;
    }
    if (entry.action == "UPDATE") {
        store.replace(entry.vehicle);
        return "OK UNDO UPDATE " + entry.vehicle.id;
    }
    if (entry.action == "DEL") {
        if (!store.add(entry.vehicle)) {
            return "ERR CAPACITY";
        }
        return "OK UNDO DEL " + entry.vehicle.id;
    }
    return "ERR EMPTY_HISTORY";
}
