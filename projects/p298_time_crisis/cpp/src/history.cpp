#include "app.hpp"

void pushHistory(App &app, const std::string &label) {
    Snapshot snap;
    snap.label = label;
    copyState(app, snap);
    app.history.push_back(snap);
    while (static_cast<int>(app.history.size()) > MAX_HISTORY) {
        app.history.erase(app.history.begin());
    }
}

std::string cmdUndo(App &app, const std::vector<std::string> &args) {
    if (args.size() != 0) {
        return "ERR ARG_COUNT";
    }
    if (app.history.empty()) {
        return "ERR NO_HISTORY";
    }
    Snapshot snap = app.history.back();
    app.history.pop_back();
    restoreState(app, snap);
    return "OK UNDO cmd=" + snap.label;
}
