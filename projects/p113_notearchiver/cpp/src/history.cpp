#include "app.hpp"
using namespace std;

static void evictOldest(App &app) {
    if (static_cast<int>(app.history.snapshots.size()) < MAX_HISTORY) {
        return;
    }
    for (size_t index = 1; index < app.history.snapshots.size(); index += 1) {
        app.history.snapshots[index - 1] = app.history.snapshots[index];
    }
    app.history.snapshots.pop_back();
}

void pushHistory(App &app) {
    evictOldest(app);
    app.history.snapshots.push_back(app.state);
}

string undoLast(App &app) {
    if (app.history.snapshots.empty()) {
        return "EMPTY_HISTORY";
    }
    app.state = app.history.snapshots.back();
    app.history.snapshots.pop_back();
    return "";
}
