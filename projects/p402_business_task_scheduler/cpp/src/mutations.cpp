#include "app.hpp"

string apply_add(Store &state, const vector<string> &tokens) {
    if ((int)tokens.size() != 7) {
        return "ERR SYNTAX";
    }
    int task_id = 0;
    int priority = 0;
    int deadline = 0;
    int effort = 0;
    string error;
    if (!parse_domain(tokens[1], 1, ID_HIGH, task_id, error)) {
        return error;
    }
    if (!is_word(tokens[2], TITLE_LIMIT) || !is_word(tokens[3], TITLE_LIMIT)) {
        return "ERR ARG";
    }
    if (!parse_domain(tokens[4], 1, 5, priority, error)) {
        return error;
    }
    if (!parse_domain(tokens[5], 0, 100000, deadline, error)) {
        return error;
    }
    if (!parse_domain(tokens[6], 1, 10000, effort, error)) {
        return error;
    }
    if (find_task(state, task_id) != NULL) {
        return "ERR EXISTS";
    }
    if ((int)state.tasks.size() >= MAX_TASKS) {
        return "ERR CAPACITY";
    }
    Task task = make_task(task_id, tokens[2], tokens[3], priority, deadline, effort);
    insert_task(state, task);
    Entry entry = Entry();
    entry.kind = "ADD";
    entry.task_id = task_id;
    record(state, entry);
    return "OK ADD " + to_string(task_id);
}

string apply_update(Store &state, const vector<string> &tokens) {
    if ((int)tokens.size() != 5) {
        return "ERR SYNTAX";
    }
    int task_id = 0;
    int priority = 0;
    int deadline = 0;
    int effort = 0;
    string error;
    if (!parse_domain(tokens[1], 1, ID_HIGH, task_id, error)) {
        return error;
    }
    if (!parse_domain(tokens[2], 1, 5, priority, error)) {
        return error;
    }
    if (!parse_domain(tokens[3], 0, 100000, deadline, error)) {
        return error;
    }
    if (!parse_domain(tokens[4], 1, 10000, effort, error)) {
        return error;
    }
    Task *task = find_task(state, task_id);
    if (task == NULL) {
        return "ERR NOTFOUND";
    }
    Entry entry = Entry();
    entry.kind = "UPDATE";
    entry.task_id = task_id;
    entry.old_priority = task->priority;
    entry.old_deadline = task->deadline;
    entry.old_effort = task->effort;
    record(state, entry);
    task->priority = priority;
    task->deadline = deadline;
    task->effort = effort;
    return "OK UPDATE " + to_string(task_id);
}

string apply_assign(Store &state, const vector<string> &tokens) {
    if ((int)tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    int task_id = 0;
    string error;
    if (!parse_domain(tokens[1], 1, ID_HIGH, task_id, error)) {
        return error;
    }
    if (!is_word(tokens[2], TITLE_LIMIT)) {
        return "ERR ARG";
    }
    Task *task = find_task(state, task_id);
    if (task == NULL) {
        return "ERR NOTFOUND";
    }
    Entry entry = Entry();
    entry.kind = "ASSIGN";
    entry.task_id = task_id;
    entry.old_assignee = task->assignee;
    record(state, entry);
    task->assignee = tokens[2];
    return "OK ASSIGN " + to_string(task_id);
}

string apply_progress(Store &state, const vector<string> &tokens) {
    if ((int)tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    int task_id = 0;
    int percent = 0;
    string error;
    if (!parse_domain(tokens[1], 1, ID_HIGH, task_id, error)) {
        return error;
    }
    if (!parse_domain(tokens[2], 0, 100, percent, error)) {
        return error;
    }
    Task *task = find_task(state, task_id);
    if (task == NULL) {
        return "ERR NOTFOUND";
    }
    Entry entry = Entry();
    entry.kind = "PROGRESS";
    entry.task_id = task_id;
    entry.old_progress = task->progress;
    record(state, entry);
    task->progress = percent;
    return "OK PROGRESS " + to_string(task_id);
}

string apply_del(Store &state, const vector<string> &tokens) {
    if ((int)tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    int task_id = 0;
    string error;
    if (!parse_domain(tokens[1], 1, ID_HIGH, task_id, error)) {
        return error;
    }
    int index = find_index(state, task_id);
    if (index < 0) {
        return "ERR NOTFOUND";
    }
    Task task = remove_at(state, index);
    Entry entry = Entry();
    entry.kind = "DEL";
    entry.task_id = task_id;
    entry.snapshot = task;
    record(state, entry);
    return "OK DEL " + to_string(task_id);
}
