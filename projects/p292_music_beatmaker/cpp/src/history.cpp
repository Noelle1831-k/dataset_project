#include "app.hpp"

void pushUndo(App &app, int kind, const std::string &id, const Hit *old) {
    if (static_cast<int>(app.history.size()) >= MAX_HISTORY) {
        app.history.erase(app.history.begin());
    }
    UndoRec record;
    record.kind = kind;
    record.id = id;
    record.hasOld = old != nullptr;
    if (old != nullptr) {
        record.old = *old;
    }
    app.history.push_back(record);
}

bool undoLast(App &app, UndoRec &record) {
    if (app.history.empty()) {
        return false;
    }
    record = app.history.back();
    app.history.pop_back();
    if (record.kind == KIND_ADD) {
        dropHit(app, record.id);
    } else if (record.kind == KIND_SET && record.hasOld) {
        Hit *hit = findHit(app, record.id);
        if (hit != nullptr) {
            *hit = record.old;
        } else {
            putHit(app, record.old);
        }
    } else if (record.kind == KIND_DEL && record.hasOld) {
        if (findHit(app, record.id) == nullptr) {
            putHit(app, record.old);
        }
    }
    return true;
}

int historyDepth(const App &app) {
    return static_cast<int>(app.history.size());
}
