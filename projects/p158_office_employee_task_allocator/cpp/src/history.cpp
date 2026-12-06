#include "app.hpp"

const int MAX_HISTORY = 1024;

void record(History &hist, const Delta &delta) {
    if ((int)hist.size() >= MAX_HISTORY) {
        hist.erase(hist.begin());
    }
    hist.push_back(delta);
}

std::string undo(Store &st, History &hist) {
    if (hist.empty()) {
        return "ERR UNDO_EMPTY";
    }
    Delta delta = hist.back();
    hist.pop_back();
    if (delta.kind == "EMP") {
        deleteEmp(st, delta.id);
    } else if (delta.kind == "TASK") {
        deleteTask(st, delta.id);
    } else if (delta.kind == "ASSIGN" || delta.kind == "MOVE") {
        Task *task = findTask(st, delta.id);
        if (task != NULL) {
            task->emp = delta.prevEmp;
        }
    } else if (delta.kind == "PROG") {
        Task *task = findTask(st, delta.id);
        if (task != NULL) {
            task->pct = delta.prevPct;
        }
    }
    return "OK UNDO " + delta.kind;
}

std::string peekKind(const History &hist) {
    if (hist.empty()) {
        return "NONE";
    }
    return hist.back().kind;
}
