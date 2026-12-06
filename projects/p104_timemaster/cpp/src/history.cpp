#include "app.hpp"

void record(Store &db, const Record &entry) {
    db.history.push_back(entry);
    while (static_cast<int>(db.history.size()) > MAX_HISTORY) {
        db.history.erase(db.history.begin());
    }
}

int historySize(const Store &db) {
    return static_cast<int>(db.history.size());
}

int projectedCount(Store &db, int count) {
    int total = taskCount(db);
    int index = static_cast<int>(db.history.size()) - 1;
    int steps = 0;
    while (steps < count && index >= 0) {
        const std::string &kind = db.history[index].kind;
        if (kind == "ADD") {
            total -= 1;
        } else if (kind == "DEL") {
            total += 1;
        }
        if (total > MAX_TASKS) {
            return -1;
        }
        index -= 1;
        steps += 1;
    }
    return total;
}

void applyInverse(Store &db, const Record &entry) {
    if (entry.kind == "ADD") {
        removeTask(db, entry.id);
        return;
    }
    if (entry.kind == "UPDATE") {
        Task *task = getTask(db, entry.id);
        if (task == NULL) {
            return;
        }
        task->priority = entry.prev.priority;
        task->duration = entry.prev.duration;
        task->slot = entry.prev.slot;
        return;
    }
    if (entry.kind == "DEL") {
        insertTask(db, entry.prev);
    }
}

UndoResult undo(Store &db, int count) {
    UndoResult result;
    result.problem = "";
    result.done = 0;
    if (count < 1 || count > historySize(db)) {
        result.problem = "RANGE";
        return result;
    }
    if (projectedCount(db, count) < 0) {
        result.problem = "FULL";
        return result;
    }
    while (result.done < count) {
        Record entry = db.history.back();
        db.history.pop_back();
        applyInverse(db, entry);
        result.done += 1;
    }
    return result;
}
