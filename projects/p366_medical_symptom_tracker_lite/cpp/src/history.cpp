#include "app.hpp"

using namespace std;

void hist_record(App &app, int id, const Entry *prior) {
    HistRec rec;
    rec.id = id;
    rec.existed = (prior != NULL);
    if (prior != NULL) {
        rec.prior = *prior;
    } else {
        rec.prior.id = id;
        rec.prior.day = 0;
        rec.prior.severity = 0;
        rec.prior.duration = 0;
    }
    if ((int)app.history.size() >= MAX_HISTORY) {
        app.history.erase(app.history.begin());
    }
    app.history.push_back(rec);
}

bool restore_snapshot(App &app, const HistRec &top) {
    if (!top.existed) {
        int index = find_index(app, top.id);
        if (index < 0) {
            return false;
        }
        remove_at(app, index);
        return true;
    }
    Entry *current = by_id(app, top.id);
    if (current != NULL) {
        current->day = top.prior.day;
        current->symptom = top.prior.symptom;
        current->severity = top.prior.severity;
        current->duration = top.prior.duration;
        return true;
    }
    Entry fresh = top.prior;
    fresh.id = top.id;
    return append_record(app, fresh);
}

void handle_undo(App &app) {
    if (app.history.empty()) {
        cout << "ERR EMPTY_HISTORY" << "\n";
        return;
    }
    HistRec top = app.history.back();
    if (!restore_snapshot(app, top)) {
        cout << "ERR CAPACITY" << "\n";
        return;
    }
    app.history.pop_back();
    cout << "OK " << (int)app.history.size() << "\n";
}
