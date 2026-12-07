#include "app.hpp"

void record_add(Store &store, const std::string &kind, const std::string &id) {
    UndoEntry entry;
    entry.kind = kind;
    entry.id = id;
    store.history.push_back(entry);
}

void record_prev(Store &store, const std::string &kind, const std::string &id, const Task &prev) {
    UndoEntry entry;
    entry.kind = kind;
    entry.id = id;
    entry.prev = copy_task(prev);
    store.history.push_back(entry);
}

std::string undo(Store &store) {
    if (store.history.empty()) {
        return "ERR EMPTY";
    }
    UndoEntry entry = store.history.back();
    store.history.pop_back();
    if (entry.kind == "TASK_ADD") {
        store.tasks.erase(entry.id);
    } else if (entry.kind == "MEMBER_ADD") {
        store.members.erase(entry.id);
    } else {
        store.tasks[entry.id] = copy_task(entry.prev);
    }
    return "OK UNDO " + std::to_string(store.history.size());
}
