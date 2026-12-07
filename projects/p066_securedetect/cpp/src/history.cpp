#include "app.hpp"

void history_record(History &history, const std::string &action,
                    const std::string &aid, const Alert &saved,
                    int old_severity, int old_score) {
    HistoryEntry entry;
    entry.action = action;
    entry.aid = aid;
    entry.saved = saved;
    entry.old_severity = old_severity;
    entry.old_score = old_score;
    history.actions.push_back(entry);
    history.events.push_back(std::make_pair(action, aid));
}

bool history_undo(History &history, Store &store, std::string &action,
                  std::string &aid) {
    if (history.actions.empty()) {
        return false;
    }
    HistoryEntry entry = history.actions.back();
    history.actions.pop_back();
    action = entry.action;
    aid = entry.aid;
    if (entry.action == "ADD") {
        store_remove(store, entry.aid);
    } else if (entry.action == "UPDATE") {
        int index = store_find(store, entry.aid);
        if (index >= 0) {
            store.items[index].severity = entry.old_severity;
            store.items[index].score = entry.old_score;
        }
    } else if (entry.action == "MITIGATE") {
        int index = store_find(store, entry.aid);
        if (index >= 0) {
            store.items[index].status = "ACTIVE";
        }
    } else if (entry.action == "DEL") {
        store_put(store, entry.saved);
    }
    return true;
}

std::vector<std::string> history_log(const History &history) {
    std::vector<std::string> lines;
    lines.push_back("LOG " + std::to_string(history.events.size()));
    int seq = 0;
    for (size_t i = 0; i < history.events.size(); i++) {
        seq += 1;
        lines.push_back("EVT " + std::to_string(seq) + " " +
                        history.events[i].first + " " +
                        history.events[i].second);
    }
    return lines;
}
