#include "app.hpp"

using namespace std;

void record(History &hist, const string &kind, int id, const Task *snapshot) {
    Record entry;
    entry.kind = kind;
    entry.id = id;
    if (snapshot != NULL) {
        entry.snapshot.valid = true;
        entry.snapshot.task = *snapshot;
    }
    hist.stack.push_back(entry);
    while (hist.stack.size() > 1000) {
        hist.stack.erase(hist.stack.begin());
    }
}

string undo(Store &db, History &hist) {
    if (hist.stack.empty()) {
        return "ERR EMPTY";
    }
    Record entry = hist.stack.back();
    hist.stack.pop_back();
    int id = entry.id;
    if (entry.kind == "ADD") {
        Task removed;
        if (!remove_task(db, id, removed)) {
            return "ERR STATE";
        }
        return "OK UNDO ADD " + to_string(id);
    }
    if (entry.kind == "UPDATE") {
        if (!replace_task(db, entry.snapshot.task)) {
            return "ERR STATE";
        }
        return "OK UNDO UPDATE " + to_string(id);
    }
    if (entry.kind == "DEL") {
        if (!insert_task(db, entry.snapshot.task)) {
            return "ERR STATE";
        }
        return "OK UNDO DEL " + to_string(id);
    }
    if (entry.kind == "DONE") {
        if (!replace_task(db, entry.snapshot.task)) {
            return "ERR STATE";
        }
        return "OK UNDO DONE " + to_string(id);
    }
    return "ERR STATE";
}
