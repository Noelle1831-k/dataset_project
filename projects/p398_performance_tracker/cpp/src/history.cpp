#include "app.hpp"

using namespace std;

void historyRecord(History &history, const string &kind, int athleteId,
                   int metric, int oldValue, const Athlete *snapshot) {
    Action action;
    action.kind = kind;
    action.athleteId = athleteId;
    action.metric = metric;
    action.oldValue = oldValue;
    if (snapshot != nullptr) {
        action.snapshot = *snapshot;
        action.hasSnapshot = true;
    }
    history.actions.push_back(action);
}

bool historyPop(History &history, Action &action) {
    if (history.actions.empty()) {
        return false;
    }
    action = history.actions.back();
    history.actions.pop_back();
    return true;
}

bool historyEmpty(const History &history) {
    return history.actions.empty();
}

size_t historySize(const History &history) {
    return history.actions.size();
}
