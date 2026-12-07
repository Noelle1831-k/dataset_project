#include "app.hpp"

History::Entry::Entry() : has_before(false) {
}

void History::record(const std::string &action, const Task *before,
                     const std::string &task_id) {
    Entry entry;
    entry.action = action;
    entry.task_id = task_id;
    entry.has_before = before != nullptr;
    if (before != nullptr) {
        entry.before = before->clone();
    }
    entries.push_back(entry);
}

bool History::empty() const {
    return entries.empty();
}

std::string History::undo(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 1) {
        return "ERR ARGS";
    }
    if (empty()) {
        return "ERR NO_HISTORY";
    }
    Entry entry = entries.back();
    entries.pop_back();
    if (entry.action == "ADD") {
        store.remove(entry.task_id);
    } else if (entry.has_before) {
        store.insert(entry.before.clone());
    }
    return "OK UNDO " + entry.action + " " + entry.task_id;
}
