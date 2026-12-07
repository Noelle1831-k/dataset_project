#include "app.hpp"

void pushAction(App &app, int kind, int ds, int slot, long long oldValue, long long newValue) {
    Action action;
    action.kind = kind;
    action.ds = ds;
    action.slot = slot;
    action.oldValue = oldValue;
    action.newValue = newValue;
    app.hist.push_back(action);
}

bool undoOne(App &app) {
    if (app.hist.size() == 0) {
        return false;
    }
    Action action = app.hist.back();
    app.hist.pop_back();
    if (action.kind == ACT_NEW) {
        removeDs(app, action.ds);
        return true;
    }
    if (action.ds < 0 || action.ds >= (int)app.sets.size()) {
        return true;
    }
    Dataset &ds = app.sets[action.ds];
    long long ignored = 0;
    if (action.kind == ACT_ADD) {
        removeAt(ds, action.slot, ignored);
    } else if (action.kind == ACT_DEL) {
        insertAt(ds, action.slot, action.oldValue);
    } else if (action.kind == ACT_SET) {
        setAt(ds, action.slot, action.oldValue, ignored);
    }
    return true;
}

int undoMany(App &app, int count) {
    if (count > (int)app.hist.size()) {
        return -1;
    }
    int applied = 0;
    while (applied < count) {
        if (!undoOne(app)) {
            break;
        }
        applied += 1;
    }
    return applied;
}
