#include "app.hpp"

using namespace std;

void snapshot(App &app) {
    if (app.history.size() >= 64) {
        app.history.erase(app.history.begin());
    }
    Snapshot entry;
    entry.tick = app.tick;
    entry.kingdoms = app.kingdoms;
    app.history.push_back(entry);
}

bool undo(App &app) {
    if (app.history.empty()) {
        return false;
    }
    Snapshot entry = app.history.back();
    app.history.pop_back();
    app.tick = entry.tick;
    app.kingdoms = entry.kingdoms;
    return true;
}

void clear_history(App &app) {
    app.history.clear();
}

int history_depth(const App &app) {
    return static_cast<int>(app.history.size());
}
