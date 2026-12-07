#include "app.hpp"

using namespace std;

string taskRow(const Task &task) {
    string row = "T " + task.id;
    row += " " + to_string(task.prio);
    row += " " + to_string(task.dur);
    row += " " + to_string(task.start);
    row += " " + to_string(task.deadline);
    row += " " + to_string(task.progress);
    row += " " + statusOf(task);
    row += " " + task.tag;
    return row;
}

bool selectTasks(const Store &store, const vector<string> &args, vector<Task> &out, string &err) {
    out.clear();
    if (args.empty()) {
        err = "ERR ARG";
        return false;
    }
    const string &mode = args[0];
    if (mode != "ALL" && mode != "OPEN" && mode != "DONE" && mode != "TAG" && mode != "WIN") {
        err = "ERR FIELD";
        return false;
    }
    vector<Task> tasks = sortedTasks(store);
    if (mode == "ALL") {
        if (args.size() != 1) {
            err = "ERR ARG";
            return false;
        }
        out = tasks;
        return true;
    }
    if (mode == "OPEN" || mode == "DONE") {
        if (args.size() != 1) {
            err = "ERR ARG";
            return false;
        }
        string wanted = mode == "OPEN" ? "open" : "done";
        for (size_t i = 0; i < tasks.size(); i += 1) {
            if (statusOf(tasks[i]) == wanted) {
                out.push_back(tasks[i]);
            }
        }
        return true;
    }
    if (mode == "TAG") {
        if (args.size() != 2) {
            err = "ERR ARG";
            return false;
        }
        for (size_t i = 0; i < tasks.size(); i += 1) {
            if (tasks[i].tag == args[1]) {
                out.push_back(tasks[i]);
            }
        }
        return true;
    }
    if (args.size() != 3) {
        err = "ERR ARG";
        return false;
    }
    int low = 0;
    int high = 0;
    if (!parseInteger(args[1], low) || !parseInteger(args[2], high)) {
        err = "ERR SYNTAX";
        return false;
    }
    if (low < 0 || high > 200000 || low >= high) {
        err = "ERR RANGE";
        return false;
    }
    for (size_t i = 0; i < tasks.size(); i += 1) {
        if (tasks[i].start < high && tasks[i].deadline > low) {
            out.push_back(tasks[i]);
        }
    }
    return true;
}
