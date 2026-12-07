#include "app.hpp"

using namespace std;

bool record_action(vector<HistoryEntry> &history, const string &action, const Road &road) {
    if (action != "ADD" && action != "UPDATE" && action != "DELETE") {
        return false;
    }
    history.push_back(HistoryEntry{action, road});
    return true;
}

bool apply_inverse(Store &store, const string &action, const Road &road) {
    if (action == "ADD") {
        store.remove(road.id);
        return true;
    }
    if (action == "UPDATE" || action == "DELETE") {
        store.put(road);
        return true;
    }
    return false;
}

bool undo(Store &store, vector<HistoryEntry> &history, string &action, string &id) {
    if (history.empty()) {
        return false;
    }
    HistoryEntry entry = history.back();
    history.pop_back();
    if (!apply_inverse(store, entry.action, entry.road)) {
        return false;
    }
    action = entry.action;
    id = entry.road.id;
    return true;
}
