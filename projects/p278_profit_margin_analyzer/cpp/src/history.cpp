#include "app.hpp"

History::History(std::size_t max_entries) : limit(max_entries) {}

void History::record(const std::string &operation, const Snapshot &snapshot) {
    if (stack.size() >= limit) {
        stack.erase(stack.begin());
    }
    HistoryEntry entry;
    entry.operation = operation;
    entry.snapshot = snapshot;
    stack.push_back(entry);
}

bool History::undo(Store &store, std::string &operation, std::string &pid) {
    if (stack.empty()) {
        return false;
    }
    HistoryEntry entry = stack.back();
    stack.pop_back();
    operation = entry.operation;
    pid = entry.snapshot.pid;
    if (entry.operation == "ADD") {
        Product removed;
        store.remove(pid, removed);
    } else if (entry.operation == "UPDATE") {
        store.replace(entry.snapshot);
    } else if (entry.operation == "DELETE") {
        store.restore(entry.snapshot);
    } else {
        return false;
    }
    return true;
}

std::string perform_undo(Store &store, History &history) {
    std::string operation;
    std::string pid;
    if (!history.undo(store, operation, pid)) {
        return "ERR EMPTY";
    }
    return "OK UNDO " + operation + " " + pid;
}
