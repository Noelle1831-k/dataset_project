#include "app.hpp"

using namespace std;

void historyPush(History &history, const Store &store, const string &op) {
    history.operations.push_back(op);
    history.snapshots.push_back(store.tasks);
    if ((int)history.operations.size() > 100) {
        history.operations.pop_front();
        history.snapshots.pop_front();
    }
}

bool historyPop(History &history, Store &store, string &op) {
    if (history.operations.empty()) {
        return false;
    }
    op = history.operations.back();
    history.operations.pop_back();
    store.tasks = history.snapshots.back();
    history.snapshots.pop_back();
    return true;
}
