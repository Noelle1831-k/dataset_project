#include "app.hpp"

void record(Store &state, const Entry &entry) {
    state.history.push_back(entry);
    while ((int)state.history.size() > HISTORY_LIMIT) {
        state.history.erase(state.history.begin());
        state.dropped++;
    }
}

string undo(Store &state) {
    if (state.history.empty()) {
        return "ERR EMPTY";
    }
    Entry entry = state.history.back();
    state.history.pop_back();
    if (entry.kind == "ADD") {
        int index = find_index(state, entry.task_id);
        if (index >= 0) {
            remove_at(state, index);
        }
        return "OK UNDO ADD " + to_string(entry.task_id);
    }
    if (entry.kind == "UPDATE") {
        Task *task = find_task(state, entry.task_id);
        if (task != NULL) {
            task->priority = entry.old_priority;
            task->deadline = entry.old_deadline;
            task->effort = entry.old_effort;
        }
        return "OK UNDO UPDATE " + to_string(entry.task_id);
    }
    if (entry.kind == "ASSIGN") {
        Task *task = find_task(state, entry.task_id);
        if (task != NULL) {
            task->assignee = entry.old_assignee;
        }
        return "OK UNDO ASSIGN " + to_string(entry.task_id);
    }
    if (entry.kind == "PROGRESS") {
        Task *task = find_task(state, entry.task_id);
        if (task != NULL) {
            task->progress = entry.old_progress;
        }
        return "OK UNDO PROGRESS " + to_string(entry.task_id);
    }
    if (entry.kind == "DEL") {
        if (find_task(state, entry.task_id) == NULL) {
            restore(state, entry.snapshot);
        }
        return "OK UNDO DEL " + to_string(entry.task_id);
    }
    return "ERR SYNTAX";
}
