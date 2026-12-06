#include "app.hpp"

using namespace std;

void history_record(History &history, const string &kind, const string &id, const Route *route) {
    if (static_cast<int>(history.entries.size()) >= MAX_HISTORY) {
        history.entries.erase(history.entries.begin());
    }
    HistoryEntry entry;
    entry.kind = kind;
    entry.id = id;
    entry.route.id = "";
    entry.route.from = "";
    entry.route.to = "";
    entry.route.minutes = 0;
    entry.route.fare = 0;
    entry.route.dist = 0;
    if (route != nullptr) {
        entry.route = *route;
    }
    history.entries.push_back(entry);
}

string history_undo(History &history, Store &store) {
    if (history.entries.empty()) {
        return "";
    }
    HistoryEntry entry = history.entries.back();
    history.entries.pop_back();
    if (entry.kind == "STOP_ADD") {
        store_remove_stop(store, entry.id);
    } else if (entry.kind == "ROUTE_ADD") {
        store_remove_route(store, entry.id);
    } else {
        store_add_route(store, entry.route);
    }
    return entry.kind;
}
