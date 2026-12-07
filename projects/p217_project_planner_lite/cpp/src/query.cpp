#include "app.hpp"

using namespace std;

string task_line(const Task &task, int today) {
    return "TASK " + to_string(task.tid) + " " + to_string(task.deadline) + " " +
        to_string(task.priority) + " " + to_string(task.effort) + " " +
        to_string(task.progress) + " " + to_string(task.done_day) + " " +
        task.status(today);
}

static bool active_less(const Task &a, const Task &b) {
    if (a.deadline != b.deadline) {
        return a.deadline < b.deadline;
    }
    if (a.priority != b.priority) {
        return a.priority > b.priority;
    }
    return a.tid < b.tid;
}

static vector<string> as_list(const vector<Task> &tasks, int today) {
    vector<string> lines;
    lines.push_back("LIST " + to_string(tasks.size()));
    for (size_t i = 0; i < tasks.size(); i += 1) {
        lines.push_back(task_line(tasks[i], today));
    }
    return lines;
}

vector<string> report_all(Store &store) {
    return as_list(store.ordered(), store.today);
}

vector<string> report_open(Store &store) {
    vector<Task> tasks;
    for (map<int, Task>::iterator it = store.tasks.begin(); it != store.tasks.end(); ++it) {
        if (it->second.status(store.today) == "OPEN") {
            tasks.push_back(it->second);
        }
    }
    sort(tasks.begin(), tasks.end(), active_less);
    return as_list(tasks, store.today);
}

vector<string> report_done(Store &store) {
    vector<Task> tasks;
    vector<Task> ordered = store.ordered();
    for (size_t i = 0; i < ordered.size(); i += 1) {
        if (ordered[i].status(store.today) == "DONE") {
            tasks.push_back(ordered[i]);
        }
    }
    return as_list(tasks, store.today);
}

vector<string> report_overdue(Store &store) {
    vector<Task> tasks;
    for (map<int, Task>::iterator it = store.tasks.begin(); it != store.tasks.end(); ++it) {
        if (it->second.status(store.today) == "OVERDUE") {
            tasks.push_back(it->second);
        }
    }
    sort(tasks.begin(), tasks.end(), active_less);
    return as_list(tasks, store.today);
}

vector<string> report_due(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return {"ERR SYNTAX"};
    }
    long long cutoff = 0;
    if (!parse_bounded(tokens[0], 0, DAY_LIMIT, cutoff)) {
        return {"ERR RANGE"};
    }
    vector<Task> tasks;
    for (map<int, Task>::iterator it = store.tasks.begin(); it != store.tasks.end(); ++it) {
        if (it->second.status(store.today) != "DONE" && it->second.deadline <= cutoff) {
            tasks.push_back(it->second);
        }
    }
    sort(tasks.begin(), tasks.end(), active_less);
    return as_list(tasks, store.today);
}

vector<string> report_task(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return {"ERR SYNTAX"};
    }
    long long tid = 0;
    if (!parse_bounded(tokens[0], 1, 1000000, tid)) {
        return {"ERR RANGE"};
    }
    Task *task = store.get((int)tid);
    if (task == NULL) {
        return {"ERR NO_TASK"};
    }
    return {task_line(*task, store.today)};
}
