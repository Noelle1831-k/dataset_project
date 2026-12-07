#include "app.hpp"

using namespace std;

HistoryEntry::HistoryEntry()
    : kind(""), key(""), payload(), has_payload(false) {
}

Action::Action()
    : seq(0), kind(""), key("") {
}

History::History()
    : counter(0) {
}

string label_for(const string &kind) {
    if (kind == "TEAM_NEW" || kind == "TEAM_UPDATE") {
        return "TEAM";
    }
    if (kind == "FIXTURE") {
        return "FIXTURE";
    }
    if (kind == "PREDICT") {
        return "PREDICT";
    }
    if (kind == "EVAL") {
        return "EVAL";
    }
    return kind;
}

void record_action(History &hist, const string &kind, const string &key, const Team *payload) {
    HistoryEntry entry;
    entry.kind = kind;
    entry.key = key;
    if (payload != NULL) {
        entry.payload = *payload;
        entry.has_payload = true;
    }
    hist.stack.push_back(entry);
    hist.counter += 1;
    Action action;
    action.seq = hist.counter;
    action.kind = kind;
    action.key = key;
    hist.log.push_back(action);
}

bool undo_action(History &hist, Store &store, string &label, string &key) {
    if (hist.stack.empty()) {
        return false;
    }
    HistoryEntry entry = hist.stack.back();
    hist.stack.pop_back();
    if (entry.kind == "TEAM_NEW") {
        store.teams.erase(entry.key);
    } else if (entry.kind == "TEAM_UPDATE") {
        store.teams[entry.key] = entry.payload;
    } else if (entry.kind == "FIXTURE") {
        store.fixtures.erase(entry.key);
    } else if (entry.kind == "PREDICT") {
        clear_prediction(store, entry.key);
    } else if (entry.kind == "EVAL") {
        clear_evaluation(store, entry.key);
    }
    label = label_for(entry.kind);
    key = entry.key;
    return true;
}

vector<Action> recent_actions(const History &hist, long long limit) {
    vector<Action> out;
    if (limit <= 0) {
        return out;
    }
    long long start = static_cast<long long>(hist.log.size()) - limit;
    if (start < 0) {
        start = 0;
    }
    long long idx = start;
    while (idx < static_cast<long long>(hist.log.size())) {
        out.push_back(hist.log[static_cast<size_t>(idx)]);
        idx += 1;
    }
    return out;
}
