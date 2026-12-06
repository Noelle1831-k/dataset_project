#include "app.hpp"

History newHistory() {
    History hist;
    hist.entries.clear();
    return hist;
}

void recordEntry(History &hist, const HistoryEntry &entry) {
    hist.entries.push_back(entry);
}

bool undoLast(Store &store, History &hist, std::string &pid_out) {
    if (hist.entries.empty()) {
        return false;
    }
    HistoryEntry entry = hist.entries.back();
    hist.entries.pop_back();
    if (entry.kind == "ADD") {
        Point removed;
        if (!removePoint(store, entry.id, removed)) {
            hist.entries.push_back(entry);
            return false;
        }
        pid_out = entry.id;
        return true;
    }
    if (entry.kind == "UPD") {
        long long previous = 0;
        if (!overwriteValue(store, entry.id, entry.old_value, previous)) {
            hist.entries.push_back(entry);
            return false;
        }
        pid_out = entry.id;
        return true;
    }
    if (entry.kind == "DEL") {
        if (!insertPoint(store, entry.id, entry.metric, entry.value)) {
            hist.entries.push_back(entry);
            return false;
        }
        pid_out = entry.id;
        return true;
    }
    hist.entries.push_back(entry);
    return false;
}
